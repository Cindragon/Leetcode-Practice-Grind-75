"""
產生 LeetCode 作品集網頁 (docs/index.html)。

資料來源全部取自 repo 本身：
  - 每個題目資料夾的 README.md（題號、標題、難度、LeetCode 連結）
  - 根目錄 README.md 的 LeetCode Topics 區塊（題目分類）
  - 資料夾內的程式檔副檔名（使用語言）
  - git log（解題日期、LeetHub 提交訊息中的 Runtime 百分比）
  - tests/ 目錄（哪些題目有 pytest 測試）

用法：
    python portfolio/build_portfolio.py
"""
from __future__ import annotations

import ast
import json
import os
import random
import re
import subprocess
import time
import urllib.error
import urllib.request
from collections import Counter, defaultdict
from datetime import date
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TEMPLATE = Path(__file__).resolve().parent / "template.html"
OUT = ROOT / "docs" / "index.html"

REPO_URL = "https://github.com/Cindragon/Leetcode-Practice-Grind-75"
BRANCH = "main"
LEETCODE_USER = "Cindragon01"
# LeetCode 抓取失敗時（例如 CI 被擋）改用最後一次成功的結果
PROFILE_CACHE = Path(__file__).resolve().parent / "leetcode_profile.json"
ID_CACHE = Path(__file__).resolve().parent / "leetcode_ids.json"

LANG_BY_EXT = {
    ".cpp": "C++",
    ".py": "Python",
    ".sql": "SQL",
    ".js": "JavaScript",
    ".ts": "TypeScript",
    ".java": "Java",
    ".sh": "Bash",
}

PROBLEM_DIR = re.compile(r"^\d{4}-[a-z0-9-]+$")
HEADER = re.compile(
    r'<h2><a href="(?P<url>[^"]+)">(?P<num>\d+)\.\s*(?P<title>.*?)</a></h2>\s*<h3>(?P<diff>Easy|Medium|Hard)</h3>'
)
TIME_PCT = re.compile(r"^Time: .*?\((?P<pct>[\d.]+)%\)")


def git(*args: str) -> str:
    return subprocess.run(
        ["git", *args], cwd=ROOT, capture_output=True, text=True, encoding="utf-8", check=True
    ).stdout


def unescape(s: str) -> str:
    return (
        s.replace("&amp;", "&").replace("&#39;", "'").replace("&quot;", '"')
        .replace("&lt;", "<").replace("&gt;", ">")
    )


def parse_topics() -> dict[str, list[str]]:
    topics: dict[str, list[str]] = defaultdict(list)
    current = None
    in_block = False
    for line in (ROOT / "README.md").read_text(encoding="utf-8").splitlines():
        if "LeetCode Topics Start" in line:
            in_block = True
            continue
        if "LeetCode Topics End" in line:
            break
        if not in_block:
            continue
        if line.startswith("## "):
            current = line[3:].strip()
        elif current and line.startswith("| ["):
            m = re.match(r"\| \[([^\]]+)\]", line)
            if m:
                topics[m.group(1)].append(current)
    return topics


def problem_key(path: str) -> str | None:
    """把檔案路徑轉成題目 slug：`0001-two-sum/x.cpp` → `two-sum`。
    以 slug 為 key，資料夾改過題號（或曾放在 `LeetCode/<難度>/`）時 git 歷史仍對得上。"""
    parts = path.split("/")
    if len(parts) >= 2 and PROBLEM_DIR.match(parts[0]):
        return parts[0][5:]
    if len(parts) >= 4 and parts[0] == "LeetCode" and PROBLEM_DIR.match(parts[2]):
        return parts[2][5:]
    return None


def problem_dirs() -> list[Path]:
    """題目資料夾：根目錄的 `NNNN-slug/`，以及 LeetHub 有時會放的 `LeetCode/<難度>/NNNN-slug/`。"""
    dirs = [p for p in ROOT.iterdir() if p.is_dir() and PROBLEM_DIR.match(p.name)]
    nested = ROOT / "LeetCode"
    if nested.is_dir():
        dirs += [p for p in nested.glob("*/*") if p.is_dir() and PROBLEM_DIR.match(p.name)]
    return sorted(dirs, key=lambda p: p.name)


def parse_git() -> tuple[dict[str, str], dict[str, float], Counter]:
    """回傳 (每題首次提交日, 每題最佳 runtime 百分比, 每日 accepted 提交數)。"""
    first_date: dict[str, str] = {}
    best_pct: dict[str, float] = {}
    daily: Counter = Counter()
    log = git("log", "--format=\x1e%ad\x1f%s", "--date=short", "--name-only")
    for chunk in log.split("\x1e"):
        if not chunk.strip():
            continue
        head, *files = chunk.strip("\n").split("\n")
        day, subject = head.split("\x1f", 1)
        folders = {problem_key(f) for f in files}
        folders.discard(None)
        is_submission = subject.startswith("Time:")
        if is_submission:
            daily[day] += 1
        m = TIME_PCT.match(subject)
        for folder in folders:
            if folder not in first_date or day < first_date[folder]:
                first_date[folder] = day
            if m:
                best_pct[folder] = max(best_pct.get(folder, 0.0), float(m.group("pct")))
    return first_date, best_pct, daily


def count_test_cases(source: str) -> int:
    """計算 test 數量，@pytest.mark.parametrize 依案例數展開（不需安裝 pytest）。"""
    total = 0
    for node in ast.walk(ast.parse(source)):
        if isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef)) and node.name.startswith("test_"):
            cases = 1
            for dec in node.decorator_list:
                if (isinstance(dec, ast.Call) and getattr(dec.func, "attr", "") == "parametrize"
                        and len(dec.args) >= 2 and isinstance(dec.args[1], (ast.List, ast.Tuple))):
                    cases *= max(len(dec.args[1].elts), 1)
            total += cases
    return total


def parse_tests() -> tuple[set[str], dict]:
    tested: set[str] = set()
    levels = []
    tests_dir = ROOT / "tests"
    total_tests = 0
    for level in sorted(p for p in tests_dir.iterdir() if p.is_dir() and p.name.startswith("level_")):
        files = sorted(level.glob("test_*.py"))
        n = 0
        for f in files:
            text = f.read_text(encoding="utf-8")
            tested.update(re.findall(r'load_solution\("([^"]+)"', text))
            try:
                n += count_test_cases(text)
            except SyntaxError as e:  # 測試檔壞掉由 pytest workflow 負責擋，不影響網站部署
                warn(f"cannot parse {f.relative_to(ROOT)}: {e}")
        total_tests += n
        levels.append({"name": level.name, "files": len(files), "tests": n})
    return tested, {"levels": levels, "test_functions": total_tests}


def warn(msg: str) -> None:
    """印出警告；在 GitHub Actions 上會顯示成 run 頁面的 annotation。"""
    print(f"::warning::{msg}" if os.environ.get("GITHUB_ACTIONS") else f"WARNING: {msg}")


def load_cache(path: Path) -> dict | None:
    try:
        cached = json.loads(path.read_text(encoding="utf-8"))
        return cached if isinstance(cached, dict) and cached else None
    except (OSError, ValueError) as e:
        warn(f"cannot read cache {path.name}: {e!r}")
        return None


def leetcode_graphql(query: str, variables: dict, attempts: int = 3) -> dict:
    """唯讀查詢，可安全重試。只重試 429、5xx 與連線錯誤，指數退避加隨機抖動。"""
    req = urllib.request.Request(
        "https://leetcode.com/graphql",
        data=json.dumps({"query": query, "variables": variables}).encode(),
        headers={"Content-Type": "application/json", "Referer": "https://leetcode.com",
                 "User-Agent": "Mozilla/5.0 (portfolio-builder)"},
    )
    for attempt in range(attempts):
        try:
            with urllib.request.urlopen(req, timeout=15) as resp:
                return json.load(resp)["data"]
        except OSError as e:  # 含 HTTPError、URLError、逾時
            retryable = not isinstance(e, urllib.error.HTTPError) or e.code == 429 or e.code >= 500
            if not retryable or attempt == attempts - 1:
                raise
            time.sleep(2 ** attempt + random.random())
    raise ValueError("attempts must be at least 1")


def fetch_profile() -> dict | None:
    """從 LeetCode 公開 GraphQL 取得帳號的總解題數；失敗時回傳快取。"""
    query = ("query($u:String!){matchedUser(username:$u){submitStatsGlobal"
             "{acSubmissionNum{difficulty count}}}}")
    try:
        data = leetcode_graphql(query, {"u": LEETCODE_USER})
        counts = {x["difficulty"]: x["count"]
                  for x in data["matchedUser"]["submitStatsGlobal"]["acSubmissionNum"]}
        profile = {
            "user": LEETCODE_USER,
            "url": f"https://leetcode.com/u/{LEETCODE_USER}/",
            "solved": counts["All"], "Easy": counts["Easy"],
            "Medium": counts["Medium"], "Hard": counts["Hard"],
            "fetched": date.today().isoformat(),
        }
        PROFILE_CACHE.write_text(json.dumps(profile, indent=2) + "\n", encoding="utf-8")
        return profile
    except Exception as e:  # 網路錯誤、被擋、格式改變都退回快取
        warn(f"LeetCode profile fetch failed ({e!r}); using cache")
        return load_cache(PROFILE_CACHE)


def fetch_id_map() -> dict[str, int]:
    """{slug: 網站上顯示的題號}，從 LeetCode 公開題目列表取得；失敗時用快取。"""
    query = ("query($s:Int,$l:Int){questionList(categorySlug:\"\",limit:$l,skip:$s,filters:{})"
             "{totalNum data{questionFrontendId titleSlug}}}")
    ids: dict[str, int] = {}
    try:
        skip, total = 0, 1
        while skip < total:
            page = leetcode_graphql(query, {"s": skip, "l": 100})["questionList"]
            total = page["totalNum"]
            if not page["data"]:  # 不完整的結果不可以蓋掉好的快取
                raise ValueError(f"empty page at skip={skip}, totalNum={total}")
            for q in page["data"]:
                if q["questionFrontendId"].isdigit():
                    ids[q["titleSlug"]] = int(q["questionFrontendId"])
            skip += 100
            time.sleep(0.3)
        ID_CACHE.write_text(json.dumps(ids, separators=(",", ":"), sort_keys=True) + "\n", encoding="utf-8")
        return ids
    except Exception as e:
        warn(f"LeetCode problem list fetch failed ({e!r}); using cache")
        return load_cache(ID_CACHE) or {}


def main() -> None:
    profile = fetch_profile()
    topics = parse_topics()
    first_date, best_pct, daily = parse_git()
    tested, test_info = parse_tests()

    ids = fetch_id_map()
    by_slug: dict[str, dict] = {}
    # 根目錄的資料夾排在前面，重複時以它為主
    for d in sorted(problem_dirs(), key=lambda p: (p.parent != ROOT, p.name)):
        rel = d.relative_to(ROOT).as_posix()
        readme = d / "README.md"
        if not readme.exists():
            continue
        m = HEADER.search(readme.read_text(encoding="utf-8"))
        if not m:
            warn(f"skipped {rel}: README header not recognised")
            continue
        slug = d.name[5:]
        langs = {LANG_BY_EXT[f.suffix] for f in d.iterdir() if f.is_file() and f.suffix in LANG_BY_EXT}
        if slug in by_slug:
            # LeetHub 有時把同一題用兩個編號各存一份：合併成一題
            p = by_slug[slug]
            p["langs"] = sorted(set(p["langs"]) | langs)
            p["topics"] = p["topics"] or topics.get(d.name, [])
            p["tested"] = p["tested"] or d.name in tested
            continue
        by_slug[slug] = {
            # README 與資料夾的編號常是 LeetCode 內部 ID，改用網站上顯示的題號
            "id": ids.get(slug, int(m.group("num"))),
            "slug": d.name,
            "title": unescape(m.group("title")),
            "difficulty": m.group("diff"),
            "url": f"https://leetcode.com/problems/{slug}/",
            "repo": f"{REPO_URL}/tree/{BRANCH}/{rel}",
            "langs": sorted(langs),
            "topics": topics.get(d.name, []),
            "date": first_date.get(slug),
            "beats": best_pct.get(slug),
            "tested": d.name in tested,
        }
    problems = sorted(by_slug.values(), key=lambda p: p["id"])

    data = {
        "generated": date.today().isoformat(),
        "repo": REPO_URL,
        "commits": int(git("rev-list", "--count", "HEAD").strip()),
        "profile": profile,
        "problems": problems,
        "daily": dict(sorted(daily.items())),
        "tests": test_info,
    }

    # "<" 轉成 \u003c，避免資料中的 </script> 或 <!-- 提前結束 script 區塊
    payload = json.dumps(data, ensure_ascii=False, separators=(",", ":")).replace("<", "\\u003c")
    html = TEMPLATE.read_text(encoding="utf-8").replace("/*__DATA__*/null", payload)
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(html, encoding="utf-8")

    diff = Counter(p["difficulty"] for p in problems)
    print(f"LeetCode profile: {profile and profile['solved']} solved")
    print(f"Wrote {OUT.relative_to(ROOT)}: {len(problems)} problems {dict(diff)}, "
          f"{len(tested)} tested, {sum(daily.values())} submissions")


if __name__ == "__main__":
    main()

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
import re
import subprocess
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
    """把檔案路徑轉成題目資料夾路徑：`0001-two-sum/x.cpp` 或 `LeetCode/Easy/3622-.../x.cpp`。"""
    parts = path.split("/")
    if len(parts) >= 2 and PROBLEM_DIR.match(parts[0]):
        return parts[0]
    if len(parts) >= 4 and parts[0] == "LeetCode" and PROBLEM_DIR.match(parts[2]):
        return "/".join(parts[:3])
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
            n += count_test_cases(text)
        total_tests += n
        levels.append({"name": level.name, "files": len(files), "tests": n})
    return tested, {"levels": levels, "test_functions": total_tests}


def fetch_profile() -> dict | None:
    """從 LeetCode 公開 GraphQL 取得帳號的總解題數；失敗時回傳快取。"""
    query = ("query($u:String!){matchedUser(username:$u){submitStatsGlobal"
             "{acSubmissionNum{difficulty count}}}}")
    req = urllib.request.Request(
        "https://leetcode.com/graphql",
        data=json.dumps({"query": query, "variables": {"u": LEETCODE_USER}}).encode(),
        headers={"Content-Type": "application/json", "Referer": "https://leetcode.com",
                 "User-Agent": "Mozilla/5.0 (portfolio-builder)"},
    )
    try:
        with urllib.request.urlopen(req, timeout=20) as resp:
            body = json.load(resp)
        counts = {x["difficulty"]: x["count"]
                  for x in body["data"]["matchedUser"]["submitStatsGlobal"]["acSubmissionNum"]}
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
        print(f"LeetCode fetch failed ({e!r}); using cache")
        if PROFILE_CACHE.exists():
            return json.loads(PROFILE_CACHE.read_text(encoding="utf-8"))
        return None


def main() -> None:
    profile = fetch_profile()
    topics = parse_topics()
    first_date, best_pct, daily = parse_git()
    tested, test_info = parse_tests()

    problems = []
    seen: set[int] = set()
    for d in problem_dirs():
        rel = d.relative_to(ROOT).as_posix()
        readme = d / "README.md"
        if not readme.exists():
            continue
        m = HEADER.search(readme.read_text(encoding="utf-8"))
        if not m or int(m.group("num")) in seen:   # 同一題若出現在兩個位置只算一次
            continue
        seen.add(int(m.group("num")))
        langs = sorted({LANG_BY_EXT[f.suffix] for f in d.iterdir() if f.is_file() and f.suffix in LANG_BY_EXT})
        problems.append({
            "id": int(m.group("num")),
            "slug": d.name,
            "title": unescape(m.group("title")),
            "difficulty": m.group("diff"),
            "url": m.group("url"),
            "repo": f"{REPO_URL}/tree/{BRANCH}/{rel}",
            "langs": langs,
            "topics": topics.get(d.name, []),
            "date": first_date.get(rel),
            "beats": best_pct.get(rel),
            "tested": d.name in tested,
        })

    data = {
        "generated": date.today().isoformat(),
        "repo": REPO_URL,
        "commits": int(git("rev-list", "--count", "HEAD").strip()),
        "profile": profile,
        "problems": problems,
        "daily": dict(sorted(daily.items())),
        "tests": test_info,
    }

    html = TEMPLATE.read_text(encoding="utf-8").replace(
        "/*__DATA__*/null", json.dumps(data, ensure_ascii=False, separators=(",", ":"))
    )
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(html, encoding="utf-8")

    diff = Counter(p["difficulty"] for p in problems)
    print(f"LeetCode profile: {profile and profile['solved']} solved")
    print(f"Wrote {OUT.relative_to(ROOT)}: {len(problems)} problems {dict(diff)}, "
          f"{len(tested)} tested, {sum(daily.values())} submissions")


if __name__ == "__main__":
    main()

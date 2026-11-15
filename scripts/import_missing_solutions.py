"""
把 LeetCode 上已 Accepted、但 LeetHub 沒同步到 repo 的題目補進來。

需要你自己 LeetCode 帳號的登入 cookie（只存在你自己的終端機環境變數裡，不會寫進任何檔案）：
    瀏覽器登入 leetcode.com → F12 → Application → Cookies → https://leetcode.com
    複製 LEETCODE_SESSION 和 csrftoken 的值

用法（PowerShell）：
    $env:LEETCODE_SESSION = "..."
    $env:LEETCODE_CSRF = "..."
    python scripts/import_missing_solutions.py            # 只列出缺少的題目（不改任何檔案）
    python scripts/import_missing_solutions.py --write    # 寫入題目資料夾與 README
    python scripts/import_missing_solutions.py --commit   # 寫入並逐題 commit（日期 = 當初 Accepted 的時間）

每題會產生和 LeetHub 相同格式的資料夾：
    NNNN-slug/NNNN-slug.<ext>   每個語言取最近一次 Accepted 的程式碼
    NNNN-slug/README.md         題目敘述（LeetHub 格式，作品集腳本會讀）
並把題目加進根目錄 README 的 LeetCode Topics 區塊。
"""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import time
import urllib.error
import urllib.request
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO_URL = "https://github.com/Cindragon/Leetcode-Practice-Grind-75"
BRANCH = "main"
PROBLEM_DIR = re.compile(r"^(\d{4})-[a-z0-9-]+$")
DELAY = 1.0  # 每次請求間隔秒數，避免被 LeetCode 限流

EXT = {
    "cpp": ".cpp", "python3": ".py", "python": ".py", "pythondata": ".py",
    "mysql": ".sql", "mssql": ".sql", "oraclesql": ".sql", "postgresql": ".sql",
    "javascript": ".js", "typescript": ".ts", "java": ".java", "c": ".c",
    "csharp": ".cs", "golang": ".go", "rust": ".rs", "kotlin": ".kt",
    "swift": ".swift", "bash": ".sh", "ruby": ".rb", "scala": ".scala", "php": ".php",
}


class LeetCode:
    def __init__(self, session: str, csrf: str):
        self.headers = {
            "Content-Type": "application/json",
            "Referer": "https://leetcode.com",
            "Origin": "https://leetcode.com",
            "User-Agent": "Mozilla/5.0",
            "Cookie": f"LEETCODE_SESSION={session}; csrftoken={csrf}",
            "x-csrftoken": csrf,
        }

    def _request(self, url: str, payload: dict | None = None) -> dict:
        data = json.dumps(payload).encode() if payload is not None else None
        req = urllib.request.Request(url, data=data, headers=self.headers)
        for attempt in range(3):
            try:
                with urllib.request.urlopen(req, timeout=30) as resp:
                    time.sleep(DELAY)
                    return json.load(resp)
            except urllib.error.HTTPError as e:
                if e.code == 429 and attempt < 2:
                    time.sleep(10 * (attempt + 1))
                    continue
                raise

    def graphql(self, query: str, **variables) -> dict:
        body = self._request("https://leetcode.com/graphql", {"query": query, "variables": variables})
        if body.get("errors"):
            raise RuntimeError(body["errors"])
        return body["data"]

    def solved(self) -> dict[int, str]:
        """{題號: slug}，所有 Accepted 的題目。"""
        status = self.graphql("query{userStatus{username isSignedIn}}")["userStatus"]
        if not status["isSignedIn"]:
            sys.exit("LeetCode 沒有認出登入狀態，請確認 LEETCODE_SESSION / LEETCODE_CSRF 是否正確、未過期。")
        print(f"已登入 LeetCode：{status['username']}")
        solved, skip = {}, 0
        while True:
            page = self.graphql(
                "query($f:UserProgressQuestionListInput){userProgressQuestionList(filters:$f)"
                "{totalNum questions{frontendId titleSlug}}}",
                f={"skip": skip, "limit": 100, "questionStatus": "SOLVED"})["userProgressQuestionList"]
            for q in page["questions"]:
                if q["frontendId"].isdigit():
                    solved[int(q["frontendId"])] = q["titleSlug"]
            skip += 100
            if skip >= page["totalNum"] or not page["questions"]:
                return solved

    def question(self, slug: str) -> dict:
        return self.graphql(
            "query($s:String!){question(titleSlug:$s){questionFrontendId title difficulty content topicTags{name}}}",
            s=slug)["question"]

    def accepted_submissions(self, slug: str) -> list[dict]:
        subs, offset = [], 0
        while True:
            page = self.graphql(
                "query($s:String!,$o:Int!,$l:Int!){questionSubmissionList(offset:$o,limit:$l,questionSlug:$s)"
                "{hasNext submissions{id lang statusDisplay timestamp}}}",
                s=slug, o=offset, l=20)["questionSubmissionList"]
            subs += [s for s in page["submissions"] or [] if s["statusDisplay"] == "Accepted"]
            if not page["hasNext"] or offset >= 200:
                return subs
            offset += 20

    def submission(self, sid: str) -> dict:
        return self.graphql(
            "query($id:Int!){submissionDetails(submissionId:$id){code timestamp runtimeDisplay "
            "runtimePercentile memoryDisplay memoryPercentile lang{name}}}",
            id=int(sid))["submissionDetails"]


def repo_problem_slugs() -> set[str]:
    """repo 裡已有的題目 slug。
    以 slug 比對而不是題號：LeetHub 常用 LeetCode 內部 ID 命名資料夾
    （例如 Binary Search 是 #704，資料夾卻叫 0792-binary-search）。"""
    dirs = [p for p in ROOT.iterdir() if p.is_dir()]
    nested = ROOT / "LeetCode"
    if nested.is_dir():
        dirs += [p for p in nested.glob("*/*") if p.is_dir()]
    return {d.name[5:] for d in dirs if PROBLEM_DIR.match(d.name)}


def git(*args: str, env: dict | None = None) -> None:
    subprocess.run(["git", *args], cwd=ROOT, check=True, env={**os.environ, **(env or {})})


def add_to_topics_readme(entries: list[tuple[str, list[str]]]) -> None:
    """把 (folder, topics) 加進根目錄 README 的 LeetCode Topics 區塊。"""
    path = ROOT / "README.md"
    lines = path.read_text(encoding="utf-8").splitlines()
    end = next(i for i, line in enumerate(lines) if "LeetCode Topics End" in line)
    for folder, topics in entries:
        row = f"| [{folder}]({REPO_URL}/tree/{BRANCH}/{folder}) |"
        for topic in topics:
            header = f"## {topic}"
            if header in lines[:end]:
                i = lines.index(header) + 3          # 跳過 "|  |" 與 "| ------- |"
                while i < end and lines[i].startswith("| ["):
                    i += 1
                block = lines[lines.index(header):i]
                if row not in block:
                    lines.insert(i, row)
                    end += 1
            else:
                lines[end:end] = [header, "|  |", "| ------- |", row]
                end += 4
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true", help="寫入題目資料夾與 README")
    ap.add_argument("--commit", action="store_true", help="寫入並逐題 commit（隱含 --write）")
    ap.add_argument("--limit", type=int, default=0, help="最多處理幾題（測試用）")
    args = ap.parse_args()
    write = args.write or args.commit

    session, csrf = os.environ.get("LEETCODE_SESSION"), os.environ.get("LEETCODE_CSRF")
    if not session or not csrf:
        sys.exit("請先設定環境變數 LEETCODE_SESSION 和 LEETCODE_CSRF（說明見檔案開頭）。")
    lc = LeetCode(session, csrf)

    solved = lc.solved()
    have = repo_problem_slugs()
    missing = sorted(qid for qid, slug in solved.items() if slug not in have)
    print(f"LeetCode Accepted: {len(solved)}，repo 已有: {len(solved) - len(missing)}，缺少: {len(missing)}")
    if args.limit:
        missing = missing[:args.limit]
    if not write:
        for qid in missing:
            print(f"  {qid:04d}-{solved[qid]}")
        print("\n確認後加上 --write 或 --commit 實際匯入。")
        return

    topic_entries, done, skipped = [], 0, []
    for n, qid in enumerate(missing, 1):
        slug = solved[qid]
        folder = f"{qid:04d}-{slug}"
        print(f"[{n}/{len(missing)}] {folder}", end=" ... ", flush=True)
        try:
            q = lc.question(slug)
            subs = lc.accepted_submissions(slug)
            latest: dict[str, dict] = {}
            for s in sorted(subs, key=lambda s: int(s["timestamp"]), reverse=True):
                latest.setdefault(s["lang"], s)
            if not latest:
                raise RuntimeError("找不到 Accepted 提交")
            d = ROOT / folder
            d.mkdir(exist_ok=True)
            details = []
            for lang, s in latest.items():
                det = lc.submission(s["id"])
                ext = EXT.get(det["lang"]["name"], f".{det['lang']['name']}")
                (d / f"{folder}{ext}").write_text(det["code"].rstrip() + "\n", encoding="utf-8")
                details.append(det)
            content = q["content"] or "<p>(題目敘述需要 LeetCode Premium)</p>"
            (d / "README.md").write_text(
                f'<h2><a href="https://leetcode.com/problems/{slug}">{q["questionFrontendId"]}. {q["title"]}</a></h2>'
                f'<h3>{q["difficulty"]}</h3><hr>{content}', encoding="utf-8")
            topic_entries.append((folder, [t["name"] for t in q["topicTags"]]))

            if args.commit:
                best = max(details, key=lambda x: x.get("runtimePercentile") or 0)
                when = datetime.fromtimestamp(int(best["timestamp"]), tz=timezone.utc).isoformat()
                msg = (f"Time: {best['runtimeDisplay']} ({(best['runtimePercentile'] or 0):.2f}%), "
                       f"Space: {best['memoryDisplay']} ({(best['memoryPercentile'] or 0):.2f}%) - imported")
                git("add", folder)
                git("commit", "-q", "-m", msg, env={"GIT_AUTHOR_DATE": when})
            done += 1
            print("ok")
        except Exception as e:
            skipped.append((folder, repr(e)))
            print(f"skip ({e})")

    if topic_entries:
        add_to_topics_readme(topic_entries)
        if args.commit:
            git("add", "README.md")
            git("commit", "-q", "-m", f"Update README - Topic Tags (import {len(topic_entries)} problems)")
    print(f"\n完成 {done} 題，略過 {len(skipped)} 題")
    for folder, err in skipped:
        print(f"  {folder}: {err}")


if __name__ == "__main__":
    main()

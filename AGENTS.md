# Leetcode-Practice-Grind-75

LeetCode 解題紀錄（C++ 為主，逐步補上 Python），附 pytest 測試與自動產生的作品集網頁。

## 指令

- 安裝：`pip install -r requirements.txt`
- 測試：`python -m pytest tests/`
- 產生作品集：`python portfolio/build_portfolio.py`（輸出 `docs/index.html`，不需 commit）
- 列出 LeetHub 漏掉的題目：`python scripts/import_missing_solutions.py`（用法與需要的 `LEETCODE_SESSION`、`LEETCODE_CSRF` 見檔案開頭）

## 結構

- `NNNN-slug/`：每題一個資料夾，內有解答與題目說明，由 LeetHub 自動同步
- `tests/`：依難度分級的 pytest 測試；`helpers/solution_loader.py` 負責載入解答
- `portfolio/`：作品集產生腳本、範本與資料
- `stats.json`：LeetHub 的統計資料

## 限制與慣例

- 資料夾與檔名維持 LeetHub 的 `NNNN-slug` 格式，測試和作品集都依賴它。
- 不要手動改 README 的 LeetCode Topics 區塊或 `stats.json`，它們由 LeetHub 維護。
- LeetHub 會直接 push 到 `main`，開工前先 `git pull`，不要改寫 `main` 的歷史。
- push 到 `main` 會執行測試（Python 3.10 到 3.12）並重新部署作品集。
- 解答要附自己的註解。

## 交接規則（所有 AI 工具共用）

- 開工前先讀 `HANDOFF.md`（目前進度），並對照 git 狀態與程式碼；不一致時以實際狀況為準，並修正文件。沒有這個檔案就建立一份。
- 收工或 commit 前更新 `HANDOFF.md`：只留現況，沒驗證過的事項標明「未驗證」。
- 指令、架構或慣例有變時，更新本檔。本檔是共用規範的唯一來源；`CLAUDE.md` 只匯入本檔，並放 Claude 專用的內容。
- 不可寫入密鑰、密碼、Token 或個資。
- 這個 repo 是公開的：`HANDOFF.md` 已列入 `.gitignore`，只留在本機，不要 commit。

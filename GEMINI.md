# Bank System 專案狀態報告

## 📅 專案進度
- [x] **階段一：核心架構 (單執行緒)** - *2026-01-22*
- [x] **階段二：併發整合 (多執行緒)** - *2026-01-22*
- [x] **階段三：進階功能與優化** - *2026-01-22*

## 🛠️ 技術決策紀錄 (符合 Effective Modern C++)

### 1. 資源管理
- **決策**: 使用 `std::shared_ptr<Account>` 與 `std::weak_ptr`。
- **原因**: 根據 **Item 19 & 20**，`shared_ptr` 用於共用所有權（如快取與主容器），而 `weak_ptr` 則用於打破循環引用或實現非擁有式的快取（Cache），避免對象生命週期被不必要地延長。
- **實作**: 透過 `std::make_shared` (Item 21) 確保效率與安全性。

### 2. 介面設計
- **決策**: 查找功能回傳 `std::optional<std::reference_wrapper<Account>>`。
- **原因**: 避免回傳原始指標（nullptr），強制呼叫者檢查結果（C++17 特性）。使用 `reference_wrapper` 是因為 `std::optional` 不能直接包裹引用。

### 3. 執行緒安全
- **決策**: 在 `Account` 基類中使用 `mutable std::mutex` 並搭配 `std::lock_guard`。
- **原因**: 根據 **Item 16**，確保 `const` 成員函式與非 `const` 函式在多執行緒環境下的數據一致性。
- **併發模型**: 根據 **Item 35 & 36**，使用 `std::async(std::launch::async, ...)` 實作任務型併發。

### 4. 非同步稽核系統
- **決策**: 實作 `AuditSystem` 使用獨立背景執行緒與條件變數（condition_variable）。
- **原因**: 確保交易操作不會因為 I/O 延遲（日誌寫入）而阻塞主邏輯執行。

## 📂 目前目錄結構
```text
C:\dev\bank-system\
├── include/
│   ├── Account.hpp          # 帳戶基底介面
│   ├── DerivedAccounts.hpp  # Savings/Checking 實作
│   └── Bank.hpp             # 銀行管理介面
├── src/
│   └── Bank.cpp             # 銀行管理實作
├── app/
│   └── main.cpp             # 應用程式入口
├── CMakeLists.txt           # 建置設定 (C++17)
└── @GEMINI.md               # 本文件 (狀態紀錄)
```

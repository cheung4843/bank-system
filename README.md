# Modern C++ Bank Management System

這是一個遵循 **Scott Meyers 《Effective Modern C++》** 指導原則開發的銀行管理系統範例專案。

## ✨ 特點
- **C++17 標準**: 使用 `std::optional`, `std::make_shared`, `std::unique_ptr` 等現代特性。
- **執行緒安全**: 透過 `std::mutex` 與 `std::lock_guard` 保護共享資源。
- **非同步稽核**: 內建 `AuditSystem` 使用背景執行緒處理日誌，避免阻塞主執行緒。
- **高效快取**: 使用 `std::weak_ptr` 實作非擁有式帳戶快取，優化重複查詢效能。
- **符合 RAII**: 嚴格管理資源生命週期，無原始指標 (raw pointer) 導致的記憶體洩漏。

## 🛠️ 建置與執行
1. 確保已安裝 CMake 與支援 C++17 的編譯器 (如 GCC 8+ 或 MSVC 2017+)。
2. 執行以下指令：
   ```bash
   cmake -S . -B build
   cmake --build build
   ./build/BankApp.exe
   ```

## 📚 遵循的 Items (部分)
- **Item 16**: 保證 `const` 成員函式的執行緒安全。
- **Item 18/19/20**: 正確使用 `unique_ptr`, `shared_ptr`, `weak_ptr`。
- **Item 21**: 優先選用 `make_shared/make_unique`。
- **Item 35/36**: 偏好以任務為基礎的併發 (Task-based concurrency)。

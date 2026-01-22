#include <iostream>
#include <thread>
#include <chrono>
#include "Bank.hpp"

/**
 * 階段三演示：稽核系統與弱引用快取
 * 根據 Effective Modern C++ Item 19, 20
 */

int main() {
    try {
        Bank myBank;

        std::cout << "--- Phase 3: Audit System & Weak Pointer Cache ---\n";

        // 1. 開啟帳戶 (稽核系統會紀錄)
        myBank.openSavingsAccount(1001, "Alice", 500.0);
        myBank.openCheckingAccount(2001, "Bob", 200.0);

        // 2. 執行交易 (非同步紀錄)
        myBank.deposit(1001, 150.0);
        myBank.withdraw(2001, 250.0);
        myBank.withdraw(1001, 50.0);

        // 3. 測試快取命中
        std::cout << "\n[Main] Requesting Alice (1001) from cache...\n";
        auto alice = myBank.getAccountFromCache(1001);
        if (alice) {
            std::cout << "[Main] Found in cache: " << (*alice)->getOwnerName() 
                      << " with balance $" << (*alice)->getBalance() << "\n";
        }

        // 4. 測試快取失效 (雖然目前沒有 delete 帳戶的 API，但邏輯已建立)
        // 在真實場景中，若 accounts.erase(1001) 被呼叫，
        // 則下一次 getAccountFromCache(1001) 的 lock() 將回傳 nullptr。

        // 5. 等待稽核日誌輸出完畢
        std::cout << "\n[Main] Waiting for audit logs to process...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        std::cout << "\n--- End of Phase 3 Demo ---\n";

    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    return 0;
}
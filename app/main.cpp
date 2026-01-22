#include <iostream>
#include <vector>
#include <future>
#include <numeric>
#include "Bank.hpp"

/**
 * 階段二模擬：併發環境下的帳戶操作
 * 根據 Effective Modern C++ Item 35, 36
 */

void stressTest() {
    Bank myBank;
    const int accountID = 1001;
    myBank.openSavingsAccount(accountID, "Concurrent Alice", 1000.0);

    auto accountOpt = myBank.getAccount(accountID);
    if (!accountOpt) return;
    
    Account& aliceAcc = accountOpt->get();

    const int numThreads = 10;
    const int operationsPerThread = 1000;
    const double depositAmount = 10.0;

    std::cout << "\n--- Starting Concurrent Stress Test ---" << std::endl;
    std::cout << "Initial Balance: $" << aliceAcc.getBalance() << std::endl;
    std::cout << "Launching " << numThreads << " threads to deposit $" << depositAmount 
              << " each, " << operationsPerThread << " times..." << std::endl;

    // Item 35, 36: 使用 std::async 搭配 std::launch::async 確保真正併發
    std::vector<std::future<void>> futures;
    
    for (int i = 0; i < numThreads; ++i) {
        futures.push_back(std::async(std::launch::async, [&aliceAcc, operationsPerThread, depositAmount]() {
            for (int j = 0; j < operationsPerThread; ++j) {
                aliceAcc.deposit(depositAmount);
            }
        }));
    }

    // 等待所有任務完成
    for (auto& f : futures) {
        f.get();
    }

    double expectedBalance = 1000.0 + (numThreads * operationsPerThread * depositAmount);
    double actualBalance = aliceAcc.getBalance();

    std::cout << "Test Completed." << std::endl;
    std::cout << "Expected Balance: $" << expectedBalance << std::endl;
    std::cout << "Actual Balance:   $" << actualBalance << std::endl;

    if (actualBalance == expectedBalance) {
        std::cout << "SUCCESS: Mutex successfully protected the balance!" << std::endl;
    } else {
        std::cout << "FAILURE: Data race detected!" << std::endl;
    }
}

int main() {
    try {
        stressTest();
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return 0;
}

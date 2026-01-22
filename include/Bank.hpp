#pragma once

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <functional>
#include "Account.hpp"
#include "AuditSystem.hpp"

class Bank {
public:
    Bank() = default;
    ~Bank() = default;

    // 禁止複製
    Bank(const Bank&) = delete;
    Bank& operator=(const Bank&) = delete;

    // 開啟帳戶 (使用 Item 21: std::make_shared)
    void openSavingsAccount(int id, const std::string& name, double balance);
    void openCheckingAccount(int id, const std::string& name, double balance);

    // 查找帳戶 (使用 C++17 std::optional)
    std::optional<std::reference_wrapper<Account>> getAccount(int id);

    // 階段三：使用 weak_ptr 進行快取 (Item 20)
    std::optional<std::shared_ptr<Account>> getAccountFromCache(int id);

    void displayAllAccounts() const;

    // 執行交易並紀錄
    void deposit(int id, double amount);
    void withdraw(int id, double amount);

private:
    // 為了支援 weak_ptr 快取與潛在的聯名帳戶，切換為 shared_ptr (Item 19)
    std::map<int, std::shared_ptr<Account>> accounts;
    
    // 階段三：快取機制
    std::map<int, std::weak_ptr<Account>> accountCache;

    // 階段三：稽核系統
    AuditSystem audit;
};

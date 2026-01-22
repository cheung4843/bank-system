#pragma once

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <functional>
#include "Account.hpp"

class Bank {
public:
    Bank() = default;
    ~Bank() = default;

    // 禁止複製
    Bank(const Bank&) = delete;
    Bank& operator=(const Bank&) = delete;

    // 開啟帳戶 (使用 Item 21: std::make_unique)
    void openSavingsAccount(int id, const std::string& name, double balance);
    void openCheckingAccount(int id, const std::string& name, double balance);

    // 查找帳戶 (使用 C++17 std::optional)
    // 這裡回傳 Account* 是因為所有權仍屬於 Bank，外部僅供操作
    std::optional<std::reference_wrapper<Account>> getAccount(int id);

    void displayAllAccounts() const;

private:
    std::map<int, std::unique_ptr<Account>> accounts;
};

#pragma once

#include <string>
#include <mutex>

class Account {
public:
    Account(int id, std::string name, double initial_balance)
        : accountNumber(id), ownerName(std::move(name)), balance(initial_balance) {}

    virtual ~Account() = default;

    // 禁止複製 (Account 應該是獨一無二的資源)
    Account(const Account&) = delete;
    Account& operator=(const Account&) = delete;

    // 支援移動 (Item 25)
    Account(Account&&) noexcept = default;
    Account& operator=(Account&&) noexcept = default;

    virtual void deposit(double amount) = 0;
    virtual bool withdraw(double amount) = 0;

    // Item 16: const 函式應保證執行緒安全，使用 mutable mutex
    double getBalance() const noexcept {
        std::lock_guard<std::mutex> lock(mtx);
        return balance;
    }

    int getAccountNumber() const noexcept {
        return accountNumber;
    }

    std::string getOwnerName() const {
        std::lock_guard<std::mutex> lock(mtx);
        return ownerName;
    }

protected:
    int accountNumber;
    std::string ownerName;
    double balance;
    mutable std::mutex mtx; // 保護 balance 與 ownerName (Item 16)
};

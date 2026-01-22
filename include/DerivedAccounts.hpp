#pragma once

#include "Account.hpp"
#include <iostream>

class SavingsAccount : public Account {
public:
    using Account::Account; // 繼承建構函式

    void deposit(double amount) override {
        std::lock_guard<std::mutex> lock(mtx);
        if (amount > 0) {
            balance += amount;
        }
    }

    bool withdraw(double amount) override {
        std::lock_guard<std::mutex> lock(mtx);
        if (amount > 0 && balance >= amount) {
            balance -= amount;
            return true;
        }
        return false;
    }
};

class CheckingAccount : public Account {
public:
    using Account::Account;

    void deposit(double amount) override {
        std::lock_guard<std::mutex> lock(mtx);
        if (amount > 0) {
            balance += amount;
        }
    }

    bool withdraw(double amount) override {
        std::lock_guard<std::mutex> lock(mtx);
        // 假設支票帳戶可以小額透支 (例如 100 元)
        if (amount > 0 && (balance + 100.0) >= amount) {
            balance -= amount;
            return true;
        }
        return false;
    }
};

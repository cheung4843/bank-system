#include "Bank.hpp"
#include "DerivedAccounts.hpp"
#include <iostream>

void Bank::openSavingsAccount(int id, const std::string& name, double balance) {
    // Item 21: 優先選用 std::make_unique 而非 new
    // Item 42: 考慮 emplace 的效能優勢
    accounts.emplace(id, std::make_unique<SavingsAccount>(id, name, balance));
    std::cout << "Opened Savings Account [" << id << "] for " << name << "\n";
}

void Bank::openCheckingAccount(int id, const std::string& name, double balance) {
    accounts.emplace(id, std::make_unique<CheckingAccount>(id, name, balance));
    std::cout << "Opened Checking Account [" << id << "] for " << name << "\n";
}

std::optional<std::reference_wrapper<Account>> Bank::getAccount(int id) {
    auto it = accounts.find(id);
    if (it != accounts.end()) {
        // 使用 reference_wrapper 因為 optional 不支援原生引用
        return std::ref(*(it->second));
    }
    return std::nullopt;
}

void Bank::displayAllAccounts() const {
    std::cout << "\n--- Bank Accounts List ---\n";
    for (const auto& [id, account] : accounts) {
        std::cout << "ID: " << id 
                  << " | Owner: " << account->getOwnerName() 
                  << " | Balance: $" << account->getBalance() << "\n";
    }
    std::cout << "--------------------------\n";
}


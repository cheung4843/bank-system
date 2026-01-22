#include "Bank.hpp"
#include "DerivedAccounts.hpp"
#include <iostream>

void Bank::openSavingsAccount(int id, const std::string& name, double balance) {
    // Item 21: 使用 std::make_shared (因為改用 shared_ptr)
    auto acc = std::make_shared<SavingsAccount>(id, name, balance);
    accounts.emplace(id, acc);
    
    // 階段三：放入 weak_ptr 快取
    accountCache[id] = acc;
    
    audit.log("Opened Savings Account [" + std::to_string(id) + "] for " + name);
}

void Bank::openCheckingAccount(int id, const std::string& name, double balance) {
    auto acc = std::make_shared<CheckingAccount>(id, name, balance);
    accounts.emplace(id, acc);
    
    accountCache[id] = acc;
    
    audit.log("Opened Checking Account [" + std::to_string(id) + "] for " + name);
}

std::optional<std::reference_wrapper<Account>> Bank::getAccount(int id) {
    auto it = accounts.find(id);
    if (it != accounts.end()) {
        return std::ref(*(it->second));
    }
    return std::nullopt;
}

std::optional<std::shared_ptr<Account>> Bank::getAccountFromCache(int id) {
    auto it = accountCache.find(id);
    if (it != accountCache.end()) {
        // Item 20: 使用 lock() 檢查 weak_ptr 指向的對象是否仍然存在
        if (auto sharedAcc = it->second.lock()) {
            audit.log("Cache Hit for account [" + std::to_string(id) + "]");
            return sharedAcc;
        } else {
            audit.log("Cache Miss (Expired) for account [" + std::to_string(id) + "]");
            accountCache.erase(it);
        }
    }
    return std::nullopt;
}

void Bank::deposit(int id, double amount) {
    auto acc = getAccount(id);
    if (acc) {
        acc->get().deposit(amount);
        audit.log("Deposit: $" + std::to_string(amount) + " to Account [" + std::to_string(id) + "]");
    }
}

void Bank::withdraw(int id, double amount) {
    auto acc = getAccount(id);
    if (acc) {
        if (acc->get().withdraw(amount)) {
            audit.log("Withdrawal: $" + std::to_string(amount) + " from Account [" + std::to_string(id) + "] - Success");
        } else {
            audit.log("Withdrawal: $" + std::to_string(amount) + " from Account [" + std::to_string(id) + "] - Failed (Insufficient funds)");
        }
    }
}

void Bank::displayAllAccounts() const {
    std::cout << "\n--- Bank Accounts List ---\\n";
    for (const auto& [id, account] : accounts) {
        std::cout << "ID: " << id 
                  << " | Owner: " << account->getOwnerName() 
                  << " | Balance: $" << account->getBalance() << "\n";
    }
    std::cout << "--------------------------\n";
}
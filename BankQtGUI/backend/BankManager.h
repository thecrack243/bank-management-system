#ifndef BANK_MANAGER_H
#define BANK_MANAGER_H

#include "Account.h"
#include "Customer.h"
#include <vector>
#include <iostream>
#include <iomanip>
using namespace std;

class BankManager {
private:
    string managerID;
    string password;

public:
    BankManager(string id, string pwd)
        : managerID(id), password(pwd) {}

    bool authenticate(string pwd) const {
        return password == pwd;
    }

    void viewAllAccounts(const vector<Account*>& accounts) const {
        cout << "\n========== ALL ACCOUNTS (ADMIN VIEW) ==========\n";
        double total = 0;
        for (auto acc : accounts) {
            acc->display();
            total += acc->getBalance();
            cout << endl;
        }
        cout << "TOTAL BANK ASSETS: $" << fixed << setprecision(2) << total << endl;
    }

    void viewAllCustomers(const vector<Customer*>& customers) const {
        cout << "\n========== ALL CUSTOMERS (ADMIN VIEW) ==========\n";
        for (auto cust : customers) {
            cust->display();
            cout << endl;
        }
    }

    void forceCloseAccount(Account* acc, vector<Account*>& accounts) {
        cout << "Admin forcing closure of account: " << acc->getAccountNumber() << endl;
        for (auto it = accounts.begin(); it != accounts.end(); ++it) {
            if (*it == acc) {
                accounts.erase(it);
                delete acc;
                cout << "Account closed successfully.\n";
                return;
            }
        }
    }

    void adjustBalance(Account* acc, double newBalance) {
        double diff = newBalance - acc->balance;
        acc->balance = newBalance;
        acc->addTransaction("ADMIN_ADJUST", diff);
        cout << "Balance adjusted to $" << fixed << setprecision(2) << newBalance << endl;
    }

    void generateSystemReport(const vector<Account*>& accounts,
                              const vector<Customer*>& customers) const {
        cout << "\n========== SYSTEM REPORT ==========\n";
        cout << "Total Customers: " << customers.size() << endl;
        cout << "Total Accounts: " << accounts.size() << endl;

        int savings = 0, checking = 0, fixed = 0;
        double totalSavings = 0, totalChecking = 0, totalFixed = 0;

        for (auto acc : accounts) {
            string type = acc->getAccountType();
            if (type == "SAVINGS") { savings++; totalSavings += acc->getBalance(); }
            else if (type == "CHECKING") { checking++; totalChecking += acc->getBalance(); }
            else if (type == "FIXED_DEPOSIT") { fixed++; totalFixed += acc->getBalance(); }
        }

        cout << "\n--- Account Breakdown ---\n";
        cout << "Savings Accounts: " << savings << " ($" << totalSavings << ")\n";
        cout << "Checking Accounts: " << checking << " ($" << totalChecking << ")\n";
        cout << "Fixed Deposit Accounts: " << fixed << " ($" << totalFixed << ")\n";
        cout << "===================================\n";
    }
};

#endif
#ifndef CHECKING_ACCOUNT_H
#define CHECKING_ACCOUNT_H

#include "Account.h"
#include <iostream>

class CheckingAccount : public Account {
private:
    double overdraftLimit;
    double overdraftFee;
    double monthlyFee;
    bool hasOverdrafted;

public:
    CheckingAccount(string accNum, string owner, double balance,
                    double overdraft = 500.0, double fee = 35.0,
                    double monthly = 12.0)
        : Account(accNum, owner, balance), overdraftLimit(overdraft),
          overdraftFee(fee), monthlyFee(monthly), hasOverdrafted(false) {}

    void deposit(double amount) override {
        if (amount > 0) {
            balance += amount;
            addTransaction("DEPOSIT", amount);
            cout << "Deposited $" << fixed << setprecision(2) << amount
                 << " to Checking Account " << accountNumber << endl;
        }
    }

    bool withdraw(double amount) override {
        double available = balance + overdraftLimit;
        if (amount > 0 && amount <= available) {
            balance -= amount;
            if (balance < 0 && !hasOverdrafted) {
                balance -= overdraftFee;
                hasOverdrafted = true;
                addTransaction("OVERDRAFT_FEE", -overdraftFee);
                cout << "Overdraft fee applied: $" << overdraftFee << endl;
            }
            addTransaction("WITHDRAW", -amount);
            cout << "Withdrawn $" << fixed << setprecision(2) << amount
                 << " from Checking Account " << accountNumber << endl;
            return true;
        }
        cout << "Exceeds overdraft limit!\n";
        return false;
    }

    double calculateInterest() override {
        return 0;
    }

    void display() const override {
        cout << *this;
        cout << "Overdraft Limit: $" << overdraftLimit << endl;
        cout << "Overdraft Fee: $" << overdraftFee << endl;
        cout << "Monthly Fee: $" << monthlyFee << endl;
    }

    string getAccountType() const override {
        return "CHECKING";
    }

    void applyMonthlyUpdate() override {
        balance -= monthlyFee;
        addTransaction("MONTHLY_FEE", -monthlyFee);
        hasOverdrafted = false;
        cout << "Monthly fee applied: $" << fixed << setprecision(2)
             << monthlyFee << endl;
    }
};

#endif
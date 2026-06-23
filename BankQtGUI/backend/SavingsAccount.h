#ifndef SAVINGS_ACCOUNT_H
#define SAVINGS_ACCOUNT_H

#include "Account.h"
#include <iostream>
#include <iomanip>

class SavingsAccount : public Account {
private:
    double interestRate;
    int withdrawalLimit;
    int withdrawalsThisMonth;

public:
    SavingsAccount(string accNum, string owner, double balance,
                   double rate = 0.025, int limit = 6)
        : Account(accNum, owner, balance), interestRate(rate),
          withdrawalLimit(limit), withdrawalsThisMonth(0) {}

    void deposit(double amount) override {
        if (amount > 0) {
            balance += amount;
            addTransaction("DEPOSIT", amount);
            cout << "Deposited $" << fixed << setprecision(2) << amount
                 << " to Savings Account " << accountNumber << endl;
        }
    }

    bool withdraw(double amount) override {
        if (withdrawalsThisMonth >= withdrawalLimit) {
            cout << "Withdrawal limit reached for this month!\n";
            return false;
        }
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            withdrawalsThisMonth++;
            addTransaction("WITHDRAW", -amount);
            cout << "Withdrawn $" << fixed << setprecision(2) << amount
                 << " from Savings Account " << accountNumber << endl;
            return true;
        }
        cout << "Insufficient funds or invalid amount!\n";
        return false;
    }

    double calculateInterest() override {
        return balance * interestRate / 12;
    }

    void display() const override {
        cout << *this;
        cout << "Interest Rate: " << interestRate * 100 << "% per year\n";
        cout << "Withdrawals this month: " << withdrawalsThisMonth
             << "/" << withdrawalLimit << endl;
    }

    string getAccountType() const override {
        return "SAVINGS";
    }

    void applyMonthlyUpdate() override {
        double interest = calculateInterest();
        balance += interest;
        addTransaction("INTEREST", interest);
        withdrawalsThisMonth = 0;
        cout << "Monthly update applied. Interest earned: $"
             << fixed << setprecision(2) << interest << endl;
    }
};

#endif
#ifndef FIXED_DEPOSIT_ACCOUNT_H
#define FIXED_DEPOSIT_ACCOUNT_H

#include "Account.h"
#include <iostream>

class FixedDepositAccount : public Account {
private:
    double interestRate;
    int termMonths;
    int monthsElapsed;
    double earlyWithdrawalPenalty;
    bool matured;

public:
    FixedDepositAccount(string accNum, string owner, double balance,
                        int term = 12, double rate = 0.045,
                        double penalty = 0.05)
        : Account(accNum, owner, balance), interestRate(rate), termMonths(term),
          monthsElapsed(0), earlyWithdrawalPenalty(penalty), matured(false) {}

    void deposit(double amount) override {
        (void)amount;
        cout << "Cannot deposit into Fixed Deposit after creation!\n";
    }

    bool withdraw(double amount) override {
        if (!matured) {
            double penaltyAmount = amount * earlyWithdrawalPenalty;
            cout << "Early withdrawal penalty: $" << penaltyAmount << endl;
            amount += penaltyAmount;
        }
        if (amount <= balance) {
            balance -= amount;
            addTransaction(matured ? "WITHDRAW" : "EARLY_WITHDRAW", -amount);
            cout << "Withdrawn $" << fixed << setprecision(2) << amount << endl;
            return true;
        }
        cout << "Insufficient funds!\n";
        return false;
    }

    double calculateInterest() override {
        return balance * interestRate / 12;
    }

    void display() const override {
        cout << *this;
        cout << "Interest Rate: " << interestRate * 100 << "% per year\n";
        cout << "Term: " << termMonths << " months\n";
        cout << "Elapsed: " << monthsElapsed << " months\n";
        cout << "Status: " << (matured ? "MATURED" : "ACTIVE") << endl;
        cout << "Early Withdrawal Penalty: " << earlyWithdrawalPenalty * 100 << "%\n";
    }

    string getAccountType() const override {
        return "FIXED_DEPOSIT";
    }

    void applyMonthlyUpdate() override {
        monthsElapsed++;
        if (monthsElapsed >= termMonths) {
            matured = true;
        }
        double interest = calculateInterest();
        balance += interest;
        addTransaction("INTEREST", interest);
        cout << "Month " << monthsElapsed << "/" << termMonths
             << ". Interest: $" << fixed << setprecision(2) << interest << endl;
    }
};

#endif
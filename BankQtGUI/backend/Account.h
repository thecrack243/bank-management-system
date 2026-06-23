#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "Transaction.h"
#include <string>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <iostream>
using namespace std;

class Account {
protected:
    string accountNumber;
    string ownerID;
    double balance;
    Transaction* transactionHead;
    int transactionCount;

    string getCurrentTimestamp() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        char buffer[20];
        sprintf(buffer, "%04d-%02d-%02d %02d:%02d:%02d",
                1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday,
                ltm->tm_hour, ltm->tm_min, ltm->tm_sec);
        return string(buffer);
    }

public:
    Account(string accNum, string owner, double initialBalance)
        : accountNumber(accNum), ownerID(owner), balance(initialBalance),
          transactionHead(nullptr), transactionCount(0) {
        if (initialBalance > 0) addTransaction("OPENING", initialBalance);
    }

    virtual ~Account() {
        Transaction* current = transactionHead;
        while (current != nullptr) {
            Transaction* temp = current;
            current = current->next;
            delete temp;
        }
    }

    string getAccountNumber() const { return accountNumber; }
    string getOwnerID() const { return ownerID; }
    double getBalance() const { return balance; }

    virtual void deposit(double amount) = 0;
    virtual bool withdraw(double amount) = 0;
    virtual double calculateInterest() = 0;
    virtual void display() const = 0;
    virtual string getAccountType() const = 0;
    virtual void applyMonthlyUpdate() = 0;

    void addTransaction(string type, double amount) {
        Transaction* newTrans = new Transaction(getCurrentTimestamp(), type, amount, balance);
        newTrans->next = transactionHead;
        transactionHead = newTrans;
        transactionCount++;
    }

    void printTransactionHistory() const {
        cout << "\n========== TRANSACTION HISTORY ==========\n";
        cout << left << setw(20) << "Date/Time"
             << setw(12) << "Type"
             << setw(12) << "Amount"
             << setw(12) << "Balance" << endl;
        cout << string(56, '-') << endl;

        Transaction* current = transactionHead;
        while (current != nullptr) {
            cout << left << setw(20) << current->timestamp
                 << setw(12) << current->type
                 << setw(12) << fixed << setprecision(2) << current->amount
                 << setw(12) << current->balanceAfter << endl;
            current = current->next;
        }
        cout << "=========================================\n";
    }

    void saveToFile(ofstream& out) const {
        out << accountNumber << " " << ownerID << " " << balance << " "
            << getAccountType() << " " << transactionCount << endl;
    }

    friend Account& operator+=(Account& acc, double amount);
    friend Account& operator-=(Account& acc, double amount);
    friend ostream& operator<<(ostream& out, const Account& acc);
    friend class BankManager;
};

inline Account& operator+=(Account& acc, double amount) {
    acc.deposit(amount);
    return acc;
}

inline Account& operator-=(Account& acc, double amount) {
    acc.withdraw(amount);
    return acc;
}

inline ostream& operator<<(ostream& out, const Account& acc) {
    out << "\n========== ACCOUNT STATEMENT ==========\n";
    out << "Account Number: " << acc.accountNumber << endl;
    out << "Owner ID: " << acc.ownerID << endl;
    out << "Account Type: " << acc.getAccountType() << endl;
    out << "Current Balance: $" << fixed << setprecision(2) << acc.balance << endl;
    out << "=======================================\n";
    return out;
}

#endif
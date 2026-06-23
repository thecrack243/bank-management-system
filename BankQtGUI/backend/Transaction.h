#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

struct Transaction {
    string timestamp;
    string type;
    double amount;
    double balanceAfter;
    Transaction* next;

    Transaction(string t, string ty, double amt, double bal)
        : timestamp(t), type(ty), amount(amt), balanceAfter(bal), next(nullptr) {}
};

#endif
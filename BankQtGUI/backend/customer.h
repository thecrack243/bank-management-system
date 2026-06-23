#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "Account.h"
#include <string>
#include <iostream>
#include <iomanip>
using namespace std;

class Customer {
protected:
    string customerID;
    string name;
    string phone;
    string address;
    Account** accounts;
    int accountCount;
    int maxAccounts;

public:
    Customer(string id, string n, string p, string addr)
        : customerID(id), name(n), phone(p), address(addr), accountCount(0) {
        maxAccounts = 10;
        accounts = new Account*[maxAccounts];
        for (int i = 0; i < maxAccounts; i++) accounts[i] = nullptr;
    }

    virtual ~Customer() {
        delete[] accounts;
    }

    string getCustomerID() const { return customerID; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
    string getAddress() const { return address; }

    virtual void display() const {
        cout << "\n========== CUSTOMER INFO ==========\n";
        cout << "ID: " << customerID << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
        cout << "Type: " << getCustomerType() << endl;
        cout << "Accounts: " << accountCount << endl;
    }

    virtual string getCustomerType() const = 0;

    bool addAccount(Account* acc) {
        if (accountCount >= maxAccounts) return false;
        accounts[accountCount++] = acc;
        return true;
    }

    bool removeAccount(string accNum) {
        for (int i = 0; i < accountCount; i++) {
            if (accounts[i]->getAccountNumber() == accNum) {
                for (int j = i; j < accountCount - 1; j++) {
                    accounts[j] = accounts[j + 1];
                }
                accountCount--;
                return true;
            }
        }
        return false;
    }

    void listAccounts() const {
        cout << "\nAccounts for " << name << ":\n";
        for (int i = 0; i < accountCount; i++) {
            cout << "  [" << i + 1 << "] " << accounts[i]->getAccountNumber()
                 << " (" << accounts[i]->getAccountType() << ") - $"
                 << fixed << setprecision(2) << accounts[i]->getBalance() << endl;
        }
    }

    Account* findAccount(string accNum) const {
        for (int i = 0; i < accountCount; i++) {
            if (accounts[i]->getAccountNumber() == accNum) {
                return accounts[i];
            }
        }
        return nullptr;
    }

    int getAccountCount() const { return accountCount; }
};

class PersonalCustomer : public Customer {
    string nationalID;
    string dateOfBirth;

public:
    PersonalCustomer(string id, string n, string p,
                     string addr, string natID, string dob)
        : Customer(id, n, p, addr), nationalID(natID), dateOfBirth(dob) {}

    string getNationalID() const { return nationalID; }
    string getDOB() const { return dateOfBirth; }

    void display() const override {
        Customer::display();
        cout << "National ID: " << nationalID << endl;
        cout << "Date of Birth: " << dateOfBirth << endl;
    }

    string getCustomerType() const override {
        return "PERSONAL";
    }
};

class BusinessCustomer : public Customer {
    string businessName;
    string taxID;
    int authorizedSigners;

public:
    BusinessCustomer(string id, string n, string p,
                     string addr, string bizName, string tax, int signers)
        : Customer(id, n, p, addr), businessName(bizName),
          taxID(tax), authorizedSigners(signers) {}

        string getBusinessName() const { return businessName; }
        string getTaxID() const { return taxID; }
        int getAuthorizedSigners() const { return authorizedSigners; }

    void display() const override {
        Customer::display();
        cout << "Business Name: " << businessName << endl;
        cout << "Tax ID: " << taxID << endl;
        cout << "Authorized Signers: " << authorizedSigners << endl;
    }

    string getCustomerType() const override {
        return "BUSINESS";
    }
};

#endif
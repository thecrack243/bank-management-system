#ifndef BANK_SYSTEM_H
#define BANK_SYSTEM_H

#include "Account.h"
#include "Customer.h"
#include "BankManager.h"
#include "SavingsAccount.h"
#include "CheckingAccount.h"
#include "FixedDepositAccount.h"
#include <vector>
#include <fstream>
using namespace std;

class BankSystem {
private:
    vector<Account*> accounts;
    vector<Customer*> customers;
    BankManager* manager;
        int nextAccountNumber;
        int nextCustomerNumber;

    string generateAccountNumber() {
        return "ACC" + to_string(nextAccountNumber++);
    }

public:
    BankSystem() : nextAccountNumber(100000), nextCustomerNumber(1) {
        manager = new BankManager("ADMIN001", "admin123");
        loadData();
    }

    ~BankSystem() {
        saveData();
        for (auto acc : accounts) delete acc;
        for (auto cust : customers) delete cust;
        delete manager;
    }

    void createPersonalCustomer(string id, string name, string phone,
                                string addr, string natID, string dob) {
        customers.push_back(new PersonalCustomer(id, name, phone, addr, natID, dob));
        cout << "Personal customer created: " << name << endl;
    }

    void createBusinessCustomer(string id, string name, string phone,
                                string addr, string bizName, string taxID,
                                int signers) {
        customers.push_back(new BusinessCustomer(id, name, phone, addr,
                                                 bizName, taxID, signers));
        cout << "Business customer created: " << name << endl;
    }

    Customer* findCustomer(string id) const {
        for (auto cust : customers) {
            if (cust->getCustomerID() == id) return cust;
        }
        return nullptr;
    }

    void listCustomers() const {
        cout << "\n========== CUSTOMER LIST ==========\n";
        for (auto cust : customers) {
            cout << cust->getCustomerID() << " - " << cust->getName()
                 << " (" << cust->getCustomerType() << ")\n";
        }
    }

    void createSavingsAccount(string customerID, double initial,
                              double rate = 0.025) {
        createSavingsAccount(customerID, initial, rate, 6);
    }

    void createSavingsAccount(string customerID, double initial,
                              double rate, int limit) {
        Customer* cust = findCustomer(customerID);
        if (!cust) {
            cout << "Customer not found!\n";
            return;
        }
        string accNum = generateAccountNumber();
        Account* acc = new SavingsAccount(accNum, customerID, initial, rate, limit);
        accounts.push_back(acc);
        cust->addAccount(acc);
        cout << "Savings account " << accNum << " created for "
             << cust->getName() << endl;
    }

    void createCheckingAccount(string customerID, double initial,
                               double overdraft = 500.0) {
        Customer* cust = findCustomer(customerID);
        if (!cust) {
            cout << "Customer not found!\n";
            return;
        }
        string accNum = generateAccountNumber();
        Account* acc = new CheckingAccount(accNum, customerID, initial, overdraft);
        accounts.push_back(acc);
        cust->addAccount(acc);
        cout << "Checking account " << accNum << " created for "
             << cust->getName() << endl;
    }

    void createFixedDepositAccount(string customerID, double initial,
                                   int term = 12, double rate = 0.045) {
        Customer* cust = findCustomer(customerID);
        if (!cust) {
            cout << "Customer not found!\n";
            return;
        }
        string accNum = generateAccountNumber();
        Account* acc = new FixedDepositAccount(accNum, customerID, initial,
                                                 term, rate);
        accounts.push_back(acc);
        cust->addAccount(acc);
        cout << "Fixed deposit account " << accNum << " created for "
             << cust->getName() << endl;
    }

    Account* findAccount(string accNum) const {
        for (auto acc : accounts) {
            if (acc->getAccountNumber() == accNum) return acc;
        }
        return nullptr;
    }

    void listAllAccounts() const {
        for (auto acc : accounts) {
            acc->display();
            cout << endl;
        }
    }

    void deposit(string accNum, double amount) {
        Account* acc = findAccount(accNum);
        if (acc) *acc += amount;
        else cout << "Account not found!\n";
    }

    void withdraw(string accNum, double amount) {
        Account* acc = findAccount(accNum);
        if (acc) *acc -= amount;
        else cout << "Account not found!\n";
    }

    void transfer(string fromAcc, string toAcc, double amount) {
        Account* from = findAccount(fromAcc);
        Account* to = findAccount(toAcc);
        if (!from || !to) {
            cout << "Invalid account number(s)!\n";
            return;
        }
        if (from->withdraw(amount)) {
            to->deposit(amount);
            cout << "Transferred $" << fixed << setprecision(2) << amount
                 << " from " << fromAcc << " to " << toAcc << endl;
        }
    }

    void applyMonthlyUpdates() {
        cout << "\n========== APPLYING MONTHLY UPDATES ==========\n";
        for (auto acc : accounts) {
            acc->applyMonthlyUpdate();
        }
    }

    bool adminLogin(string password) const {
        return manager->authenticate(password);
    }

    void adminViewAll() const {
        manager->viewAllAccounts(accounts);
        manager->viewAllCustomers(customers);
    }

    void adminCloseAccount(string accNum) {
        Account* acc = findAccount(accNum);
        if (acc) {
            manager->forceCloseAccount(acc, const_cast<vector<Account*>&>(accounts));
            for (auto cust : customers) {
                cust->removeAccount(accNum);
            }
        }
    }

    void adminAdjustBalance(string accNum, double newBalance) {
        Account* acc = findAccount(accNum);
        if (acc) manager->adjustBalance(acc, newBalance);
    }

    void adminGenerateReport() const {
        manager->generateSystemReport(accounts, customers);
    }

    // Expose internal vectors for adapters/UI
    const vector<Customer*>& getCustomers() const { return customers; }
    const vector<Account*>& getAccounts() const { return accounts; }

    void saveData() {
        ofstream out("data/accounts.txt");
        if (!out) return;
        out << nextAccountNumber << endl;
        out << accounts.size() << endl;
        for (auto acc : accounts) {
            acc->saveToFile(out);
        }
        out.close();
        cout << "Data saved successfully.\n";
    }

    void loadData() {
        ifstream in("data/accounts.txt");
        if (!in) return;
        in >> nextAccountNumber;
        int count;
        in >> count;
        in.close();
    }

        // Expose next customer number for adapters to persist and format IDs
        int getNextCustomerNumber() const { return nextCustomerNumber; }
        void setNextCustomerNumber(int n) { nextCustomerNumber = n; }
};

#endif
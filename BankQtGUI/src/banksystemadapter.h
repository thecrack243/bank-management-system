#ifndef BANKSYSTEMADAPTER_H
#define BANKSYSTEMADAPTER_H

#include <QObject>
#include <QString>
#include <QVector>
#include <QDateTime>

// Include your existing headers
#include "../backend/BankSystem.h"
#include "../backend/Account.h"
#include "../backend/Customer.h"
#include "../backend/Transaction.h"

struct CustomerInfo {
    QString id;
    QString name;
    QString type;
    QString phone;
    int accountCount;
};

struct AccountInfo {
    QString number;
    QString ownerID;
    QString ownerName;
    QString type;
    double balance;
    QString details; // Extra info like interest rate, overdraft, etc.
};

struct TransactionInfo {
    QString timestamp;
    QString type;
    double amount;
    double balanceAfter;
};

struct DashboardStats {
    int totalCustomers;
    int totalAccounts;
    double totalAssets;
    int savingsCount;
    int checkingCount;
    int fixedDepositCount;
};

class BankSystemAdapter : public QObject
{
    Q_OBJECT

public:
    explicit BankSystemAdapter(QObject *parent = nullptr);
    ~BankSystemAdapter();

    // Customer operations
    bool createPersonalCustomer(const QString &id, const QString &name, 
                                const QString &phone, const QString &address,
                                const QString &nationalID, const QString &dob);
    bool createBusinessCustomer(const QString &id, const QString &name,
                                const QString &phone, const QString &address,
                                const QString &businessName, const QString &taxID,
                                int authorizedSigners);
    // Peek next formatted customer ID (e.g., C001) without incrementing
    QString peekNextCustomerID() const;
    QVector<CustomerInfo> getAllCustomers() const;

    // Account operations
    bool createSavingsAccount(const QString &customerID, double initial,
                              double rate = 0.025, int limit = 6);
    bool createCheckingAccount(const QString &customerID, double initial,
                               double overdraft = 500.0);
    bool createFixedDepositAccount(const QString &customerID, double initial,
                                   int term = 12, double rate = 0.045);
    QVector<AccountInfo> getAllAccounts() const;
    AccountInfo getAccount(const QString &accountNumber) const;

    // Transactions
    bool deposit(const QString &accountNumber, double amount);
    bool withdraw(const QString &accountNumber, double amount);
    bool transfer(const QString &fromAcc, const QString &toAcc, double amount);
    QVector<TransactionInfo> getTransactionHistory(const QString &accountNumber) const;

    // Monthly updates
    void applyMonthlyUpdates();

    // Admin
    bool adminLogin(const QString &password);
    bool isAdminLoggedIn() const { return adminAuthenticated; }
    void adminLogout();
    DashboardStats getDashboardStats() const;
    QString generateSystemReport() const;
    bool forceCloseAccount(const QString &accountNumber);
    bool adjustBalance(const QString &accountNumber, double newBalance);

    // Persistence
    void saveData();
    void loadData();

    // Logging
    void log(const QString &message, const QString &type = "INFO");
    QString getSystemLog() const;

signals:
    void dataChanged();
    void errorOccurred(const QString &error);
    void successMessage(const QString &msg);
    void logMessage(const QString &msg);

private:
    BankSystem *bankSystem;
    bool adminAuthenticated;
    QStringList systemLog;

    QString stdToQt(const std::string &str) const;
    std::string qtToStd(const QString &str) const;
    QString getCustomerName(const QString &customerID) const;
    
};

#endif // BANKSYSTEMADAPTER_H

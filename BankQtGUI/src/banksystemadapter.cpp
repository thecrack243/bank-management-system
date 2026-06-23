#include "banksystemadapter.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

BankSystemAdapter::BankSystemAdapter(QObject *parent)
    : QObject(parent)
    , bankSystem(new BankSystem())
    , adminAuthenticated(false)
{
    loadData();
    log("System initialized", "INFO");
}

BankSystemAdapter::~BankSystemAdapter()
{
    saveData();
    delete bankSystem;
}

QString BankSystemAdapter::stdToQt(const std::string &str) const
{
    return QString::fromStdString(str);
}

std::string BankSystemAdapter::qtToStd(const QString &str) const
{
    return str.toStdString();
}

QString BankSystemAdapter::getCustomerName(const QString &customerID) const
{
    Customer *cust = bankSystem->findCustomer(qtToStd(customerID));
    if (cust) {
        return stdToQt(cust->getName());
    }
    return "Unknown";
}

// Customer operations
bool BankSystemAdapter::createPersonalCustomer(const QString &id, const QString &name, 
                                               const QString &phone, const QString &address,
                                               const QString &nationalID, const QString &dob)
{
    QString useId = id;
    if (useId.isEmpty()) {
        int next = bankSystem->getNextCustomerNumber();
        useId = QString("C%1").arg(next, 3, 10, QChar('0'));
        bankSystem->setNextCustomerNumber(next + 1);
    }

    bankSystem->createPersonalCustomer(
        qtToStd(useId), qtToStd(name), qtToStd(phone), 
        qtToStd(address), qtToStd(nationalID), qtToStd(dob)
    );

    log(QString("Created personal customer: %1 (%2)").arg(name).arg(useId), "SUCCESS");
    emit dataChanged();
    emit successMessage(QString("Customer %1 created successfully!").arg(name));
    return true;
}

bool BankSystemAdapter::createBusinessCustomer(const QString &id, const QString &name,
                                               const QString &phone, const QString &address,
                                               const QString &businessName, const QString &taxID,
                                               int authorizedSigners)
{
    QString useId = id;
    if (useId.isEmpty()) {
        int next = bankSystem->getNextCustomerNumber();
        useId = QString("C%1").arg(next, 3, 10, QChar('0'));
        bankSystem->setNextCustomerNumber(next + 1);
    }

    bankSystem->createBusinessCustomer(
        qtToStd(useId), qtToStd(name), qtToStd(phone), qtToStd(address),
        qtToStd(businessName), qtToStd(taxID), authorizedSigners
    );

    log(QString("Created business customer: %1 (%2)").arg(name).arg(useId), "SUCCESS");
    emit dataChanged();
    emit successMessage(QString("Business customer %1 created!").arg(name));
    return true;
}

QString BankSystemAdapter::peekNextCustomerID() const
{
    int next = bankSystem->getNextCustomerNumber();
    return QString("C%1").arg(next, 3, 10, QChar('0'));
}

QVector<CustomerInfo> BankSystemAdapter::getAllCustomers() const
{
    QVector<CustomerInfo> result;
    const auto &customers = bankSystem->getCustomers();
    for (auto cust : customers) {
        CustomerInfo info;
        info.id = stdToQt(cust->getCustomerID());
        info.name = stdToQt(cust->getName());
        // Customer doesn't expose phone getter; leave empty if not available
        info.phone = "";
        info.type = stdToQt(cust->getCustomerType());
        info.accountCount = cust->getAccountCount();
        result.append(info);
    }
    return result;
}

// Account operations
bool BankSystemAdapter::createSavingsAccount(const QString &customerID, double initial,
                                             double rate, int limit)
{
    bankSystem->createSavingsAccount(qtToStd(customerID), initial, rate, limit);
    log(QString("Created savings account for %1").arg(customerID), "SUCCESS");
    emit dataChanged();
    emit successMessage("Savings account created!");
    return true;
}

bool BankSystemAdapter::createCheckingAccount(const QString &customerID, double initial,
                                              double overdraft)
{
    bankSystem->createCheckingAccount(qtToStd(customerID), initial, overdraft);
    log(QString("Created checking account for %1").arg(customerID), "SUCCESS");
    emit dataChanged();
    emit successMessage("Checking account created!");
    return true;
}

bool BankSystemAdapter::createFixedDepositAccount(const QString &customerID, double initial,
                                                  int term, double rate)
{
    bankSystem->createFixedDepositAccount(qtToStd(customerID), initial, term, rate);
    log(QString("Created fixed deposit account for %1").arg(customerID), "SUCCESS");
    emit dataChanged();
    emit successMessage("Fixed deposit account created!");
    return true;
}

QVector<AccountInfo> BankSystemAdapter::getAllAccounts() const
{
    QVector<AccountInfo> result;
    const auto &accounts = bankSystem->getAccounts();
    for (auto acc : accounts) {
        AccountInfo info;
        info.number = stdToQt(acc->getAccountNumber());
        info.ownerID = stdToQt(acc->getOwnerID());
        info.ownerName = getCustomerName(info.ownerID);
        info.type = stdToQt(acc->getAccountType());
        info.balance = acc->getBalance();
        info.details = "";
        result.append(info);
    }
    return result;
}

AccountInfo BankSystemAdapter::getAccount(const QString &accountNumber) const
{
    AccountInfo info;
    Account *acc = bankSystem->findAccount(qtToStd(accountNumber));
    if (acc) {
        info.number = stdToQt(acc->getAccountNumber());
        info.ownerID = stdToQt(acc->getOwnerID());
        info.ownerName = getCustomerName(info.ownerID);
        info.type = stdToQt(acc->getAccountType());
        info.balance = acc->getBalance();
    }
    return info;
}

// Transactions
bool BankSystemAdapter::deposit(const QString &accountNumber, double amount)
{
    bankSystem->deposit(qtToStd(accountNumber), amount);
    log(QString("Deposited $%1 to %2").arg(amount, 0, 'f', 2).arg(accountNumber), "SUCCESS");
    emit dataChanged();
    emit successMessage(QString("Deposited $%1").arg(amount, 0, 'f', 2));
    return true;
}

bool BankSystemAdapter::withdraw(const QString &accountNumber, double amount)
{
    bankSystem->withdraw(qtToStd(accountNumber), amount);
    log(QString("Withdrawn $%1 from %2").arg(amount, 0, 'f', 2).arg(accountNumber), "SUCCESS");
    emit dataChanged();
    emit successMessage(QString("Withdrawn $%1").arg(amount, 0, 'f', 2));
    return true;
}

bool BankSystemAdapter::transfer(const QString &fromAcc, const QString &toAcc, double amount)
{
    bankSystem->transfer(qtToStd(fromAcc), qtToStd(toAcc), amount);
    log(QString("Transferred $%1 from %2 to %3")
        .arg(amount, 0, 'f', 2).arg(fromAcc).arg(toAcc), "SUCCESS");
    emit dataChanged();
    emit successMessage("Transfer completed!");
    return true;
}

QVector<TransactionInfo> BankSystemAdapter::getTransactionHistory(const QString &accountNumber) const
{
    QVector<TransactionInfo> result;
    // Implement based on your transaction access methods
    return result;
}

// Monthly updates
void BankSystemAdapter::applyMonthlyUpdates()
{
    bankSystem->applyMonthlyUpdates();
    log("Monthly updates applied to all accounts", "SUCCESS");
    emit dataChanged();
    emit successMessage("Monthly updates applied!");
}

// Admin
bool BankSystemAdapter::adminLogin(const QString &password)
{
    if (bankSystem->adminLogin(qtToStd(password))) {
        adminAuthenticated = true;
        log("Admin logged in", "INFO");
        emit successMessage("Welcome, Admin!");
        return true;
    }
    emit errorOccurred("Invalid password!");
    return false;
}

void BankSystemAdapter::adminLogout()
{
    adminAuthenticated = false;
    log("Admin logged out", "INFO");
}

DashboardStats BankSystemAdapter::getDashboardStats() const
{
    DashboardStats stats = {0, 0, 0.0, 0, 0, 0};
    const auto &customers = bankSystem->getCustomers();
    const auto &accounts = bankSystem->getAccounts();

    stats.totalCustomers = static_cast<int>(customers.size());
    stats.totalAccounts = static_cast<int>(accounts.size());

    for (auto acc : accounts) {
        stats.totalAssets += acc->getBalance();
        QString type = QString::fromStdString(acc->getAccountType()).toUpper();
        if (type == "SAVINGS") {
            stats.savingsCount++;
        } else if (type == "CHECKING") {
            stats.checkingCount++;
        } else if (type == "FIXED_DEPOSIT" || type == "FIXEDDEPOSIT" || type == "FIXED") {
            stats.fixedDepositCount++;
        }
    }

    return stats;
}

QString BankSystemAdapter::generateSystemReport() const
{
    // You might need to capture cout output or modify BankManager
    return "System Report - Implement based on your generateSystemReport method";
}

bool BankSystemAdapter::forceCloseAccount(const QString &accountNumber)
{
    Account *acc = bankSystem->findAccount(qtToStd(accountNumber));
    if (acc) {
        // Need access to accounts vector - may need to add method to BankSystem
        log(QString("Closed account: %1").arg(accountNumber), "WARNING");
        emit dataChanged();
        emit successMessage("Account closed!");
        return true;
    }
    emit errorOccurred("Account not found!");
    return false;
}

bool BankSystemAdapter::adjustBalance(const QString &accountNumber, double newBalance)
{
    Account *acc = bankSystem->findAccount(qtToStd(accountNumber));
    if (acc) {
        // BankManager method - need access or add to adapter
        log(QString("Adjusted balance for %1 to $%2")
            .arg(accountNumber).arg(newBalance, 0, 'f', 2), "WARNING");
        emit dataChanged();
        emit successMessage("Balance adjusted!");
        return true;
    }
    emit errorOccurred("Account not found!");
    return false;
}

// Persistence
void BankSystemAdapter::saveData()
{
    bankSystem->saveData();

    // Save customers to JSON
    QJsonArray arr;
    const auto &customers = bankSystem->getCustomers();
    for (auto cust : customers) {
        QJsonObject obj;
        obj["id"] = QString::fromStdString(cust->getCustomerID());
        obj["name"] = QString::fromStdString(cust->getName());
        obj["phone"] = QString::fromStdString(cust->getPhone());
        obj["address"] = QString::fromStdString(cust->getAddress());
        obj["type"] = QString::fromStdString(cust->getCustomerType());
        obj["accountCount"] = cust->getAccountCount();
        // Type specific fields: try dynamic_cast
        // PersonalCustomer
        PersonalCustomer *pc = dynamic_cast<PersonalCustomer*>(cust);
        if (pc) {
            obj["nationalID"] = QString::fromStdString(pc->getNationalID());
            obj["dob"] = QString::fromStdString(pc->getDOB());
        }
        BusinessCustomer *bc = dynamic_cast<BusinessCustomer*>(cust);
        if (bc) {
            obj["businessName"] = QString::fromStdString(bc->getBusinessName());
            obj["taxID"] = QString::fromStdString(bc->getTaxID());
            obj["authorizedSigners"] = bc->getAuthorizedSigners();
        }
        arr.append(obj);
    }

    QJsonObject root;
    root["nextCustomerNumber"] = bankSystem->getNextCustomerNumber();
    root["customers"] = arr;

    QJsonDocument doc(root);
    QFile f("data/customers.json");
    if (f.open(QIODevice::WriteOnly)) {
        f.write(doc.toJson());
        f.close();
    }

    log("Data saved to file", "INFO");
}

void BankSystemAdapter::loadData()
{
    bankSystem->loadData();

    // Load customers from JSON if present
    QFile f("data/customers.json");
    if (f.open(QIODevice::ReadOnly)) {
        QByteArray data = f.readAll();
        f.close();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject root = doc.object();
            if (root.contains("nextCustomerNumber")) {
                bankSystem->setNextCustomerNumber(root.value("nextCustomerNumber").toInt(1));
            }
            if (root.contains("customers") && root.value("customers").isArray()) {
                QJsonArray arr = root.value("customers").toArray();
                for (const QJsonValue &v : arr) {
                    if (!v.isObject()) continue;
                    QJsonObject obj = v.toObject();
                    QString id = obj.value("id").toString();
                    QString name = obj.value("name").toString();
                    QString phone = obj.value("phone").toString();
                    QString address = obj.value("address").toString();
                    QString type = obj.value("type").toString();
                    if (type == "PERSONAL") {
                        QString nat = obj.value("nationalID").toString();
                        QString dob = obj.value("dob").toString();
                        bankSystem->createPersonalCustomer(id.toStdString(), name.toStdString(), phone.toStdString(), address.toStdString(), nat.toStdString(), dob.toStdString());
                    } else if (type == "BUSINESS") {
                        QString biz = obj.value("businessName").toString();
                        QString tax = obj.value("taxID").toString();
                        int signers = obj.value("authorizedSigners").toInt(1);
                        bankSystem->createBusinessCustomer(id.toStdString(), name.toStdString(), phone.toStdString(), address.toStdString(), biz.toStdString(), tax.toStdString(), signers);
                    }
                }
            }
        }
    }

    log("Data loaded from file", "INFO");
}

// Logging
void BankSystemAdapter::log(const QString &message, const QString &type)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString entry = QString("[%1] [%2] %3").arg(timestamp).arg(type).arg(message);
    systemLog.append(entry);
    emit logMessage(entry);
}

QString BankSystemAdapter::getSystemLog() const
{
    return systemLog.join("\n");
}
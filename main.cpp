#include "BankSystem.h"
#include "Utils.h"
#include "Colors.h"
#include <iostream>
using namespace std;

void printHeader(const string& title) {
    cout << CYAN << BOLD;

    cout << R"(

 _   _                     ____              _
| \ | | _____  ___   _ ___| __ )  __ _ _ __ | | __
|  \| |/ _ \ \/ / | | / __|  _ \ / _` | '_ \| |/ /
| |\  |  __/>  <| |_| \__ \ |_) | (_| | | | |   <
|_| \_|\___/_/\_\\__,_|___/____/ \__,_|_| |_|_|\_\

)";

    cout << RESET;

    cout << YELLOW;
    cout << "========================================================\n";
    cout << "                    " << title << "\n";
    cout << "========================================================\n";
    cout << RESET << endl;
}

void customerMenu(BankSystem& bank) {
    int choice;
    do {
        clearScreen();
        printHeader("CUSTOMER OPERATIONS");
        cout << GREEN << " [1] Create Personal Customer\n";
        cout << GREEN << " [2] Create Business Customer\n";
        cout << GREEN << " [3] List Customers\n";
        cout << GREEN << " [4] Create Savings Account\n";
        cout << GREEN << " [5] Create Checking Account\n";
        cout << GREEN << " [6] Create Fixed Deposit Account\n";
        cout << GREEN << " [7] List Accounts\n";
        cout << GREEN << " [8] Deposit\n";
        cout << GREEN << " [9] Withdraw\n";
        cout << GREEN << " [10] Transfer\n";
        cout << GREEN << " [11] View Account Statement\n";
        cout << GREEN << " [12] View Transaction History\n";
        cout << GREEN << " [13] Apply Monthly Updates\n";
        cout << GREEN << " [0] Back to Main Menu\n";
        cout << RESET;

        cout << "\nChoice: ";
        cin >> choice;
        cin.ignore();

        string id, name, phone, addr, natID, dob, bizName, taxID;
        string accNum, fromAcc, toAcc;
        double amount, rate, initial;
        int term, signers, limit;

        switch (choice) {
            case 1:
                id = getStringInput("Customer ID: ");
                name = getStringInput("Name: ");
                phone = getStringInput("Phone: ");
                addr = getStringInput("Address: ");
                natID = getStringInput("National ID: ");
                dob = getStringInput("Date of Birth (YYYY-MM-DD): ");
                bank.createPersonalCustomer(id, name, phone, addr, natID, dob);
                break;
            case 2:
                id = getStringInput("Customer ID: ");
                name = getStringInput("Name: ");
                phone = getStringInput("Phone: ");
                addr = getStringInput("Address: ");
                bizName = getStringInput("Business Name: ");
                taxID = getStringInput("Tax ID: ");
                signers = getIntInput("Authorized Signers: ");
                bank.createBusinessCustomer(id, name, phone, addr, bizName, taxID, signers);
                break;
            case 3:
                bank.listCustomers();
                break;
            case 4:
                id = getStringInput("Customer ID: ");
                initial = getDoubleInput("Initial Deposit: ");
                rate = getDoubleInput("Interest Rate (default 0.025): ");
                limit = getIntInput("Withdrawal Limit (default 6): ");
                bank.createSavingsAccount(id, initial, rate, limit);
                break;
            case 5:
                id = getStringInput("Customer ID: ");
                initial = getDoubleInput("Initial Deposit: ");
                bank.createCheckingAccount(id, initial);
                break;                
            case 6:
                id = getStringInput("Customer ID: ");
                initial = getDoubleInput("Initial Deposit: ");
                term = getIntInput("Term (months, default 12): ");
                rate = getDoubleInput("Interest Rate (default 0.045): ");
                bank.createFixedDepositAccount(id, initial, term, rate);
                break;
            //List accounts
            case 7:
                bank.listAllAccounts();
                break;
            case 8:
                accNum = getStringInput("Account Number: ");
                amount = getDoubleInput("Amount: ");
                bank.deposit(accNum, amount);
                break;
            case 9:
                accNum = getStringInput("Account Number: ");
                amount = getDoubleInput("Amount: ");
                bank.withdraw(accNum, amount);
                break;
            case 10:
                fromAcc = getStringInput("From Account: ");
                toAcc = getStringInput("To Account: ");
                amount = getDoubleInput("Amount: ");
                bank.transfer(fromAcc, toAcc, amount);
                break;
            case 11: {
                accNum = getStringInput("Account Number: ");
                Account* acc = bank.findAccount(accNum);
                if (acc) cout << *acc;
                break;
            }
            case 12: {
                accNum = getStringInput("Account Number: ");
                Account* acc = bank.findAccount(accNum);
                if (acc) acc->printTransactionHistory();
                break;
            }
            case 13:
                bank.applyMonthlyUpdates();
                break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

void adminMenu(BankSystem& bank) {
    string pwd = getStringInput("Enter admin password: ");
    if (!bank.adminLogin(pwd)) {
        cout << "Invalid password!\n";
        pauseScreen();
        return;
    }

    int choice;
    do {
        printHeader("ADMIN PANEL");
        cout << GREEN   << " [1] View All Accounts & Customers\n";
        cout << GREEN  << " [2] Generate System Report\n";
        cout << GREEN    << " [3] Force Close Account\n";
        cout << GREEN << " [4] Adjust Account Balance\n";
        cout << GREEN  << " [0] Back to Main Menu\n";
        cout << RESET;

        cout << "\nChoice: ";
        cin >> choice;
        cin.ignore();

        string accNum;
        double newBalance;

        switch (choice) {
            case 1:
                bank.adminViewAll();
                break;
            case 2:
                bank.adminGenerateReport();
                break;
            case 3:
                accNum = getStringInput("Account to close: ");
                bank.adminCloseAccount(accNum);
                break;
            case 4:
                accNum = getStringInput("Account Number: ");
                newBalance = getDoubleInput("New Balance: ");
                bank.adminAdjustBalance(accNum, newBalance);
                break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

int main() {
    BankSystem bank;

    int choice;

    do {
        clearScreen();

        printHeader("BANK MANAGEMENT SYSTEM");

        cout << WHITE;
        cout << " [1] Customer Operations\n";
        cout << " [2] Admin Panel\n";
        cout << " [0] Exit System\n";
        cout << RESET;

        cout << BLUE;
        cout << "\n--------------------------------------------------------\n";
        cout << RESET;

        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {

            case 1:
                customerMenu(bank);
                break;

            case 2:
                adminMenu(bank);
                break;

            case 0:
                clearScreen();

                cout << GREEN;
                cout << R"(

                    ========================================================
                            Thank you for using NexusBank System
                    ========================================================

                    )";
                cout << RESET;
                break;

            default:
                cout << RED << "\n[ERROR] Invalid choice!\n" << RESET;
                pauseScreen();
        }

    } while (choice != 0);

    return 0;
}
# 🏦 Bank Management System

A comprehensive **C++ Object-Oriented Programming** final project demonstrating core banking operations through both a **console application** and a **modern Qt-based GUI**.

![Dashboard](img/dashboard.png)

---

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Screenshots](#screenshots)
- [Installation](#installation)
  - [Console Version](#console-version)
  - [GUI Version (Qt)](#gui-version-qt)
- [Usage](#usage)
- [OOP Concepts Demonstrated](#oop-concepts-demonstrated)
- [Technologies Used](#technologies-used)
- [Report](#report)
- [Author](#author)

---

## 🎯 Overview

This Bank Management System implements real-world banking operations including:

- **Account Management**: Savings, Checking, and Fixed Deposit accounts
- **Customer Management**: Personal and Business customers
- **Transaction Processing**: Deposits, withdrawals, transfers
- **Administrative Oversight**: Manager controls, reports, monthly updates
- **File Persistence**: Data saved and loaded between sessions

The project includes **two interfaces**:
1. **Console Application** — Interactive terminal with ANSI color coding
2. **Qt GUI Application** — Modern dark-themed graphical interface

Both versions share the same **backend architecture**, demonstrating clean separation of concerns and code reusability.

---

## ✨ Features

### Account Types
| Type | Key Features |
|------|-------------|
| **Savings Account** | Interest earning, monthly withdrawal limit |
| **Checking Account** | Overdraft protection with configurable limits and fees |
| **Fixed Deposit** | Fixed term with interest rate, early withdrawal penalty |

### Customer Types
- **Personal Customer**: Name, phone, address, national ID, date of birth
- **Business Customer**: Business name, tax ID, authorized signers

### Core Operations
- ✅ Create and manage customers (up to 10 accounts per customer)
- ✅ Open/close accounts with unique auto-generated IDs
- ✅ Deposit, withdraw, and transfer funds
- ✅ View transaction history with timestamps
- ✅ Apply monthly interest and fees automatically
- ✅ Password-protected admin panel
- ✅ File-based data persistence

---

## 📁 Project Structure

```
C++_final_project/
│
├── Account.h                  # Abstract base class for all accounts
├── BankManager.h              # Admin management class
├── BankSystem.h               # Core banking system logic
├── CheckingAccount.h          # Checking account with overdraft
├── Colors.h                   # ANSI color codes for console
├── customer.h                 # Customer base and derived classes
├── FixedDepositAccount.h      # Fixed deposit with maturity logic
├── main.cpp                   # Console application entry point
├── SavingsAccount.h           # Savings account with interest
├── Transaction.h              # Transaction record (linked list)
├── Utils.h                    # Utility functions
├── banking_system.exe         # Compiled console executable
│
├── BankQtGUI/                 # Qt GUI Application
│   ├── BankQtGUI.pro          # Qt project file
│   ├── backend/               # Shared backend headers
│   │   ├── Account.h
│   │   ├── BankManager.h
│   │   ├── BankSystem.h
│   │   ├── CheckingAccount.h
│   │   ├── Colors.h
│   │   ├── customer.h
│   │   ├── FixedDepositAccount.h
│   │   ├── SavingsAccount.h
│   │   ├── Transaction.h
│   │   └── Utils.h
│   └── src/                   # GUI source files
│       ├── main.cpp
│       ├── mainwindow.cpp/h    # Main application window
│       ├── sidebar.cpp/h       # Navigation sidebar
│       ├── banksystemadapter.cpp/h  # Backend-Qt bridge
│       ├── dashboardpage.cpp/h # Dashboard tab
│       ├── customerspage.cpp/h # Customers tab
│       ├── accountspage.cpp/h  # Accounts tab
│       ├── transactionspage.cpp/h # Transactions tab
│       ├── adminpage.cpp/h     # Admin tab
│       ├── toast.cpp/h         # Notification system
│
├── data/                      # Runtime data files
│   ├── account.txt
│   └── bank_data.json
│
├── final-report/              # Course final report
│   └── final_report.pdf
│
├── img/                       # GUI Screenshots
│   ├── dashboard.png
│   ├── customers.png
│   ├── accounts.png
│   ├── transaction.png
│   └── admin.png
│
└── output/
    └── main.exe
```

---

## 📸 Screenshots

### 🏠 Dashboard
System overview with statistics and quick navigation.

![Dashboard](img/dashboard.png)

### 👤 Customers
Create and manage Personal and Business customers with dynamic forms.

![Customers](img/customers.png)

### 💳 Accounts
Open and manage Savings, Checking, and Fixed Deposit accounts.

![Accounts](img/accounts.png)

### 💰 Transactions
Process deposits, withdrawals, and transfers with real-time validation.

![Transactions](img/transaction.png)

### 🔐 Admin Panel
Password-protected system management and reports.

![Admin](img/admin.png)

---

## 🚀 Installation

### Prerequisites

- **C++ Compiler**: MinGW-w64 (Windows) or GCC (Linux/macOS)
- **Qt 6.x**: For GUI version ([Download Qt](https://www.qt.io/download))
- **qmake** or **CMake**: Qt build tools

### Console Version

```bash
# Clone the repository
git clone https://github.com/YOUR_USERNAME/bank-management-system.git
cd bank-management-system

# Compile with g++
g++ -std=c++17 -o banking_system main.cpp

# Run
./banking_system.exe
```

### GUI Version (Qt)

```bash
# Navigate to Qt project
cd BankQtGUI

# Generate Makefile
qmake BankQtGUI.pro

# Build
mingw32-make          # Windows
make                  # Linux/macOS

# Run
cd release
./BankQtGUI.exe       # Windows
./BankQtGUI           # Linux/macOS
```

> **Note**: The GUI version requires the `backend/` folder to be in the include path. The `.pro` file is already configured for this.

---

## 🎮 Usage

### Console Application

1. Run `banking_system.exe`
2. Navigate menus using number keys
3. Create customers → Create accounts → Perform transactions
4. Use Admin login (`admin` / `admin123`) for management functions

### GUI Application

1. Launch `BankQtGUI.exe`
2. Use the **sidebar** to navigate between tabs:
   - **Dashboard** — System overview
   - **Customers** — Add/view customers
   - **Accounts** — Open/manage accounts
   - **Transactions** — Deposit/withdraw/transfer
   - **Admin** — System reports and controls
3. Follow on-screen forms with inline validation

---

## 🧠 OOP Concepts Demonstrated

| Concept | Implementation |
|---------|---------------|
| **Inheritance** | `Account` → `SavingsAccount`, `CheckingAccount`, `FixedDepositAccount` |
| **Polymorphism** | `vector<Account*>` storing all account types uniformly |
| **Encapsulation** | Private state with public interface methods |
| **Abstraction** | Pure virtual functions in `Account` and `Customer` base classes |
| **Operator Overloading** | `operator+=`, `operator-=`, `operator<<` |
| **Friend Functions** | `BankManager` access to private members |
| **Adapter Pattern** | `BankSystemAdapter` bridging backend and Qt GUI |

---

## 🛠️ Technologies Used

| Layer | Technology |
|-------|-----------|
| **Language** | C++17 |
| **GUI Framework** | Qt 6.x |
| **Build System** | qmake / MinGW |
| **Data Format** | Text files (.txt) + JSON (.json) |
| **Version Control** | Git |

---

## 📄 Report

The complete course final report is available in [`final-report/final_report.pdf`](final-report/final_report.pdf).

It covers:
- Background and Significance
- Literature Review
- Research Objectives
- Requirements Analysis
- System Design & Architecture
- Implementation Details
- Testing and Results
- **GUI Implementation**
- Summary and Future Improvements

---

## 👤 Author

**Ngoyi Ilunga Herve Emmanuel**
- 📚 Course: Object-Oriented Programming in C++

---

## 📜 License

This project was developed for educational purposes as part of a university course assignment.

---

> *"A comprehensive banking application demonstrating inheritance, polymorphism, and modern C++ practices."*

QT       += core gui widgets

CONFIG += c++17

TARGET = BankQtGUI
TEMPLATE = app

# Fix for MinGW 13 + Qt 6.11 compatibility
win32-g++ {
    QMAKE_CXXFLAGS += -D__USE_MINGW_ANSI_STDIO=0
    DEFINES += _CRT_SECURE_NO_WARNINGS
}

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/sidebar.cpp \
    src/dashboardpage.cpp \
    src/customerspage.cpp \
    src/accountspage.cpp \
    src/transactionspage.cpp \
    src/adminpage.cpp \
    src/banksystemadapter.cpp \
    src/toast.cpp

HEADERS += \
    src/mainwindow.h \
    src/sidebar.h \
    src/dashboardpage.h \
    src/customerspage.h \
    src/accountspage.h \
    src/transactionspage.h \
    src/adminpage.h \
    src/banksystemadapter.h \
    src/toast.h \
    backend/Account.h \
    backend/BankSystem.h \
    backend/BankManager.h \
    backend/Customer.h \
    backend/SavingsAccount.h \
    backend/CheckingAccount.h \
    backend/FixedDepositAccount.h \
    backend/Transaction.h \
    backend/Colors.h \
    backend/Utils.h

INCLUDEPATH += backend/
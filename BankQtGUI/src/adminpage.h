#ifndef ADMINPAGE_H
#define ADMINPAGE_H

#include <QWidget>
#include <QStackedWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>
#include <QTableWidget>
#include <QDoubleSpinBox>
#include "banksystemadapter.h"

class AdminPage : public QWidget
{
    Q_OBJECT

public:
    explicit AdminPage(BankSystemAdapter *bank, QWidget *parent = nullptr);
    void refresh();

private slots:
    void onLoginClicked();
    void onLogoutClicked();
    void onApplyMonthlyClicked();
    void onGenerateReportClicked();
    void onCloseAccountClicked();
    void onAdjustBalanceClicked();

private:
    BankSystemAdapter *m_bank;
    QStackedWidget *m_stack;

    // Login overlay
    QWidget *m_loginWidget;
    QLineEdit *m_passwordEdit;
    QPushButton *m_loginBtn;
    QLabel *m_loginStatus;

    // Admin dashboard
    QWidget *m_dashboardWidget;
    QLabel *m_statCustomers;
    QLabel *m_statAccounts;
    QLabel *m_statSavings;
    QLabel *m_statChecking;
    QLabel *m_statFixed;
    QLabel *m_statAssets;
    QLineEdit *m_closeAccountEdit;
    QLineEdit *m_adjustAccountEdit;
    QDoubleSpinBox *m_adjustAmountSpin;
    QTextEdit *m_systemLog;
    QPushButton *m_logoutBtn;

    void setupLoginOverlay();
    void setupAdminDashboard();
    void updateStats();
    void updateLog();
    void showDashboard();
    void showLogin();
};

#endif // ADMINPAGE_H

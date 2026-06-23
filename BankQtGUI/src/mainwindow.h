#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QHBoxLayout>
#include <QStackedWidget>
#include "sidebar.h"
#include "banksystemadapter.h"
#include "dashboardpage.h"
#include "customerspage.h"
#include "accountspage.h"
#include "transactionspage.h"
#include "adminpage.h"
#include "toast.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onPageSelected(Sidebar::Page page);
    void onDataChanged();
    void onError(const QString &msg);
    void onSuccess(const QString &msg);
    void onLogMessage(const QString &msg);

private:
    BankSystemAdapter *m_bank;
    Sidebar *m_sidebar;
    QStackedWidget *m_contentStack;
    Toast *m_toast;

    DashboardPage *m_dashboard;
    CustomersPage *m_customers;
    AccountsPage *m_accounts;
    TransactionsPage *m_transactions;
    AdminPage *m_admin;

    void setupUI();
    void connectSignals();
};

#endif // MAINWINDOW_H

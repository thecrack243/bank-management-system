#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>

class Sidebar : public QWidget
{
    Q_OBJECT

public:
    enum Page { Dashboard, Customers, Accounts, Transactions, Admin };

    explicit Sidebar(QWidget *parent = nullptr);

    void setActivePage(Page page);

signals:
    void pageSelected(Page page);

private:
    QVBoxLayout *m_layout;
    QLabel *m_logoLabel;
    QPushButton *m_btnDashboard;
    QPushButton *m_btnCustomers;
    QPushButton *m_btnAccounts;
    QPushButton *m_btnTransactions;
    QPushButton *m_btnAdmin;

    void setupUI();
    void createNavButton(QPushButton *btn, const QString &text, const QString &icon);
    void clearActiveStyles();
};

#endif // SIDEBAR_H

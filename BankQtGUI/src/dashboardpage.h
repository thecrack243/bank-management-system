#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include <QWidget>
#include <QTableWidget>
#include <QLabel>
#include <QPlainTextEdit>
#include "banksystemadapter.h"

class DashboardPage : public QWidget
{
    Q_OBJECT

public:
    explicit DashboardPage(BankSystemAdapter *bank, QWidget *parent = nullptr);
    void refresh();

private:
    BankSystemAdapter *m_bank;

    // Stat cards
    QLabel *m_statCustomers;
    QLabel *m_statAccounts;
    QLabel *m_statAssets;
    QLabel *m_statSavings;

    // Recent accounts table
    QTableWidget *m_recentTable;

    void setupUI();
    QWidget* createStatCard(const QString &label, const QString &number, const QString &color);
    void updateStats();
    void updateRecentAccounts();
};

#endif // DASHBOARDPAGE_H

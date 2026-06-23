#include "dashboardpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QHeaderView>
#include <QFrame>

DashboardPage::DashboardPage(BankSystemAdapter *bank, QWidget *parent)
    : QWidget(parent)
    , m_bank(bank)
{
    setupUI();
    refresh();
}

void DashboardPage::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    mainLayout->setSpacing(24);

    // Title
    QLabel *title = new QLabel("Dashboard", this);
    title->setObjectName("titleLabel");
    mainLayout->addWidget(title);

    QLabel *subtitle = new QLabel("Overview of your banking system", this);
    subtitle->setObjectName("subtitleLabel");
    mainLayout->addWidget(subtitle);

    mainLayout->addSpacing(16);

    // Stat cards row
    QHBoxLayout *statsLayout = new QHBoxLayout();
    statsLayout->setSpacing(20);

    QWidget *card1 = createStatCard("Total Customers", "0", "#3b82f6");
    m_statCustomers = card1->findChild<QLabel*>("statNumber");
    statsLayout->addWidget(card1);

    QWidget *card2 = createStatCard("Total Accounts", "0", "#10b981");
    m_statAccounts = card2->findChild<QLabel*>("statNumber");
    statsLayout->addWidget(card2);

    QWidget *card3 = createStatCard("Total Assets", "$0.00", "#f59e0b");
    m_statAssets = card3->findChild<QLabel*>("statNumber");
    statsLayout->addWidget(card3);

    QWidget *card4 = createStatCard("Savings", "0", "#8b5cf6");
    m_statSavings = card4->findChild<QLabel*>("statNumber");
    statsLayout->addWidget(card4);

    mainLayout->addLayout(statsLayout);

    mainLayout->addSpacing(24);

    // Recent Accounts section
    QLabel *recentLabel = new QLabel("Recent Accounts", this);
    recentLabel->setStyleSheet("color: #e2e8f0; font-size: 18px; font-weight: bold;");
    mainLayout->addWidget(recentLabel);

    m_recentTable = new QTableWidget(this);
    m_recentTable->setColumnCount(4);
    m_recentTable->setHorizontalHeaderLabels(QStringList() << "Account #" << "Type" << "Balance" << "Owner ID");
    m_recentTable->horizontalHeader()->setStretchLastSection(true);
    m_recentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_recentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_recentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_recentTable->setAlternatingRowColors(true);
    m_recentTable->verticalHeader()->setVisible(false);
    m_recentTable->setMaximumHeight(300);
    mainLayout->addWidget(m_recentTable);

    mainLayout->addStretch();
}

QWidget* DashboardPage::createStatCard(const QString &label, const QString &number, const QString &color)
{
    QFrame *card = new QFrame(this);
    card->setObjectName("cardFrame");
    card->setStyleSheet(QString(
        "QFrame#cardFrame {"
        "   background-color: #1e293b;"
        "   border: 1px solid #334155;"
        "   border-radius: 12px;"
        "}"
    ).arg(color));
    card->setMinimumHeight(120);

    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(8);

    QLabel *labelWidget = new QLabel(label, card);
    labelWidget->setObjectName("statLabel");
    labelWidget->setStyleSheet("color: #94a3b8; font-size: 12px; text-transform: uppercase; font-weight: bold; background: transparent;");
    layout->addWidget(labelWidget);

    QLabel *numberWidget = new QLabel(number, card);
    numberWidget->setObjectName("statNumber");
    numberWidget->setStyleSheet(QString("color: %1; font-size: 32px; font-weight: bold; background: transparent;").arg(color));
    layout->addWidget(numberWidget);

    return card;
}

void DashboardPage::refresh()
{
    updateStats();
    updateRecentAccounts();
}

void DashboardPage::updateStats()
{
    DashboardStats stats = m_bank->getDashboardStats();

    m_statCustomers->setText(QString::number(stats.totalCustomers));
    m_statAccounts->setText(QString::number(stats.totalAccounts));
    m_statAssets->setText(QString("$%1").arg(stats.totalAssets, 0, 'f', 2));
    m_statSavings->setText(QString::number(stats.savingsCount));
}

void DashboardPage::updateRecentAccounts()
{
    QVector<AccountInfo> accounts = m_bank->getAllAccounts();

    m_recentTable->setRowCount(accounts.size());

    for (int i = 0; i < accounts.size(); ++i) {
        m_recentTable->setItem(i, 0, new QTableWidgetItem(accounts[i].number));
        m_recentTable->setItem(i, 1, new QTableWidgetItem(accounts[i].type));
        m_recentTable->setItem(i, 2, new QTableWidgetItem(QString("$%1").arg(accounts[i].balance, 0, 'f', 2)));
        m_recentTable->setItem(i, 3, new QTableWidgetItem(accounts[i].ownerID));
    }
}

#include "sidebar.h"
#include <QSpacerItem>
#include <QSizePolicy>

Sidebar::Sidebar(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void Sidebar::setupUI()
{
    setFixedWidth(220);
    setStyleSheet("background-color: #0b1120;");

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(16, 24, 16, 16);
    m_layout->setSpacing(8);

    // Logo
    m_logoLabel = new QLabel("🏦 NexusBank", this);
    m_logoLabel->setObjectName("logoLabel");
    m_logoLabel->setStyleSheet("color: #f8fafc; font-size: 22px; font-weight: bold; padding: 8px 0;");
    m_layout->addWidget(m_logoLabel);

    m_layout->addSpacing(32);

    // Navigation buttons
    m_btnDashboard = new QPushButton("Dashboard", this);
    createNavButton(m_btnDashboard, "Dashboard", "📊");
    connect(m_btnDashboard, &QPushButton::clicked, [this]() { emit pageSelected(Dashboard); });
    m_layout->addWidget(m_btnDashboard);

    m_btnCustomers = new QPushButton("Customers", this);
    createNavButton(m_btnCustomers, "Customers", "👤");
    connect(m_btnCustomers, &QPushButton::clicked, [this]() { emit pageSelected(Customers); });
    m_layout->addWidget(m_btnCustomers);

    m_btnAccounts = new QPushButton("Accounts", this);
    createNavButton(m_btnAccounts, "Accounts", "💳");
    connect(m_btnAccounts, &QPushButton::clicked, [this]() { emit pageSelected(Accounts); });
    m_layout->addWidget(m_btnAccounts);

    m_btnTransactions = new QPushButton("Transactions", this);
    createNavButton(m_btnTransactions, "Transactions", "💰");
    connect(m_btnTransactions, &QPushButton::clicked, [this]() { emit pageSelected(Transactions); });
    m_layout->addWidget(m_btnTransactions);

    m_btnAdmin = new QPushButton("Admin", this);
    createNavButton(m_btnAdmin, "Admin", "🔒");
    connect(m_btnAdmin, &QPushButton::clicked, [this]() { emit pageSelected(Admin); });
    m_layout->addWidget(m_btnAdmin);

    m_layout->addStretch();

    // Version label
    QLabel *versionLabel = new QLabel("v2.0 • C++ Final Project", this);
    versionLabel->setStyleSheet("color: #475569; font-size: 11px; padding: 8px;");
    m_layout->addWidget(versionLabel);

    setActivePage(Dashboard);
}

void Sidebar::createNavButton(QPushButton *btn, const QString &text, const QString &icon)
{
    btn->setText(QString(" %1  %2").arg(icon).arg(text));
    btn->setFixedHeight(48);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(
        "QPushButton {"
        "   background-color: transparent;"
        "   color: #94a3b8;"
        "   border: none;"
        "   border-radius: 8px;"
        "   text-align: left;"
        "   padding-left: 16px;"
        "   font-size: 14px;"
        "   font-weight: 500;"
        "}"
        "QPushButton:hover {"
        "   background-color: #1e293b;"
        "   color: #e2e8f0;"
        "}"
    );
}

void Sidebar::setActivePage(Page page)
{
    clearActiveStyles();

    QPushButton *activeBtn = nullptr;
    switch (page) {
    case Dashboard: activeBtn = m_btnDashboard; break;
    case Customers: activeBtn = m_btnCustomers; break;
    case Accounts: activeBtn = m_btnAccounts; break;
    case Transactions: activeBtn = m_btnTransactions; break;
    case Admin: activeBtn = m_btnAdmin; break;
    }

    if (activeBtn) {
        activeBtn->setStyleSheet(
            "QPushButton {"
            "   background-color: #3b82f6;"
            "   color: white;"
            "   border: none;"
            "   border-radius: 8px;"
            "   text-align: left;"
            "   padding-left: 16px;"
            "   font-size: 14px;"
            "   font-weight: bold;"
            "}"
        );
    }
}

void Sidebar::clearActiveStyles()
{
    QList<QPushButton*> buttons = {m_btnDashboard, m_btnCustomers, m_btnAccounts, 
                                    m_btnTransactions, m_btnAdmin};
    for (auto *btn : buttons) {
        btn->setStyleSheet(
            "QPushButton {"
            "   background-color: transparent;"
            "   color: #94a3b8;"
            "   border: none;"
            "   border-radius: 8px;"
            "   text-align: left;"
            "   padding-left: 16px;"
            "   font-size: 14px;"
            "   font-weight: 500;"
            "}"
            "QPushButton:hover {"
            "   background-color: #1e293b;"
            "   color: #e2e8f0;"
            "}"
        );
    }
}

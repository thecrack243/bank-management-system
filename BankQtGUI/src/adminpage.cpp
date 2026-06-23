#include "adminpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QFrame>
#include <QScrollBar>
#include <QDateTime>
#include <QPlainTextEdit>

AdminPage::AdminPage(BankSystemAdapter *bank, QWidget *parent)
    : QWidget(parent)
    , m_bank(bank)
{
    m_stack = new QStackedWidget(this);

    setupLoginOverlay();
    setupAdminDashboard();  // m_systemLog is created here

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(m_stack);

    // Check if already logged in
    if (m_bank->isAdminLoggedIn()) {
        showDashboard();
    } else {
        showLogin();
    }

    // Connect to bank signals - AFTER setupAdminDashboard creates m_systemLog
    connect(m_bank, &BankSystemAdapter::logMessage, this, [this](const QString &msg) {
        if (m_systemLog) {  // Safety check
            m_systemLog->append(msg);
        }
    });
}

void AdminPage::setupLoginOverlay()
{
    m_loginWidget = new QWidget(this);
    m_loginWidget->setStyleSheet("background-color: #0f1419;");

    QVBoxLayout *layout = new QVBoxLayout(m_loginWidget);
    layout->setAlignment(Qt::AlignCenter);

    // Login card
    QFrame *card = new QFrame(m_loginWidget);
    card->setFixedSize(400, 320);
    card->setStyleSheet(
        "QFrame {"
        "   background-color: #1e293b;"
        "   border: 1px solid #334155;"
        "   border-radius: 16px;"
        "}"
    );

    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(40, 40, 40, 40);
    cardLayout->setSpacing(20);

    QLabel *title = new QLabel("Authentication Required", card);
    title->setStyleSheet("color: #e2e8f0; font-size: 22px; font-weight: bold;");
    title->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(title);

    // (subtitle removed) keep small spacing between title and password field
    cardLayout->addSpacing(10);

    m_passwordEdit = new QLineEdit(card);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText("Password");
    m_passwordEdit->setFixedHeight(48);
    m_passwordEdit->setStyleSheet(
        "QLineEdit {"
        "   background-color: #0f172a;"
        "   color: #f8fafc;"
        "   border: 1px solid #334155;"
        "   border-radius: 8px;"
        "   padding: 0 16px;"
        "   font-size: 14px;"
        "}"
    );
    cardLayout->addWidget(m_passwordEdit);

    m_loginStatus = new QLabel(card);
    m_loginStatus->setStyleSheet("color: #ef4444; font-size: 12px;");
    m_loginStatus->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(m_loginStatus);

    m_loginBtn = new QPushButton("Login", card);
    m_loginBtn->setFixedHeight(48);
    m_loginBtn->setCursor(Qt::PointingHandCursor);
    connect(m_loginBtn, &QPushButton::clicked, this, &AdminPage::onLoginClicked);
    cardLayout->addWidget(m_loginBtn);

    cardLayout->addStretch();

    layout->addWidget(card, 0, Qt::AlignCenter);

    m_stack->addWidget(m_loginWidget);
}

void AdminPage::setupAdminDashboard()
{
    m_dashboardWidget = new QWidget(this);

    QVBoxLayout *mainLayout = new QVBoxLayout(m_dashboardWidget);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    mainLayout->setSpacing(24);

    // Header with logout
    QHBoxLayout *headerLayout = new QHBoxLayout();

    QLabel *title = new QLabel("Admin Dashboard", m_dashboardWidget);
    title->setObjectName("titleLabel");
    headerLayout->addWidget(title);

    headerLayout->addStretch();

    m_logoutBtn = new QPushButton("Logout", m_dashboardWidget);
    m_logoutBtn->setObjectName("dangerButton");
    m_logoutBtn->setFixedSize(100, 40);
    connect(m_logoutBtn, &QPushButton::clicked, this, &AdminPage::onLogoutClicked);
    headerLayout->addWidget(m_logoutBtn);

    mainLayout->addLayout(headerLayout);

    // Stat cards
    QHBoxLayout *statsLayout = new QHBoxLayout();
    statsLayout->setSpacing(16);

    auto createStatCard = [this](const QString &label, const QString &color) -> QPair<QFrame*, QLabel*> {
        QFrame *card = new QFrame(m_dashboardWidget);
        card->setStyleSheet(QString(
            "QFrame {"
            "   background-color: #1e293b;"
            "   border: 1px solid #334155;"
            "   border-radius: 12px;"
            "}"
        ).arg(color));
        card->setMinimumHeight(100);

        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(16, 12, 16, 12);

        QLabel *lbl = new QLabel(label, card);
        lbl->setStyleSheet("color: #94a3b8; font-size: 11px; text-transform: uppercase; font-weight: bold;");
        cl->addWidget(lbl);

        QLabel *num = new QLabel("0", card);
        num->setStyleSheet(QString("color: %1; font-size: 28px; font-weight: bold;").arg(color));
        cl->addWidget(num);

        return {card, num};
    };

    auto [card1, num1] = createStatCard("Customers", "#3b82f6");
    m_statCustomers = num1;
    statsLayout->addWidget(card1);

    auto [card2, num2] = createStatCard("Accounts", "#10b981");
    m_statAccounts = num2;
    statsLayout->addWidget(card2);

    auto [card3, num3] = createStatCard("Savings", "#8b5cf6");
    m_statSavings = num3;
    statsLayout->addWidget(card3);

    auto [card4, num4] = createStatCard("Checking", "#f59e0b");
    m_statChecking = num4;
    statsLayout->addWidget(card4);

    auto [card5, num5] = createStatCard("Fixed Deposit", "#ec4899");
    m_statFixed = num5;
    statsLayout->addWidget(card5);

    auto [card6, num6] = createStatCard("Total Assets", "#14b8a6");
    m_statAssets = num6;
    statsLayout->addWidget(card6);

    mainLayout->addLayout(statsLayout);

    // Middle section - Operations and Account Management
    QHBoxLayout *middleLayout = new QHBoxLayout();
    middleLayout->setSpacing(24);

    // System Operations
    QGroupBox *opsGroup = new QGroupBox("System Operations", m_dashboardWidget);
    opsGroup->setStyleSheet(
        "QGroupBox {"
        "   font-size: 16px;"
        "   font-weight: bold;"
        "   color: #e2e8f0;"
        "   border: 1px solid #334155;"
        "   border-radius: 12px;"
        "   margin-top: 16px;"
        "   padding: 20px;"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   left: 16px;"
        "   padding: 0 8px;"
        "}"
    );

    QVBoxLayout *opsLayout = new QVBoxLayout(opsGroup);
    opsLayout->setSpacing(12);

    QPushButton *monthlyBtn = new QPushButton("Apply Monthly Updates", opsGroup);
    monthlyBtn->setFixedHeight(44);
    connect(monthlyBtn, &QPushButton::clicked, this, &AdminPage::onApplyMonthlyClicked);
    opsLayout->addWidget(monthlyBtn);

    QPushButton *reportBtn = new QPushButton("Generate Report", opsGroup);
    reportBtn->setObjectName("secondaryButton");
    reportBtn->setFixedHeight(44);
    connect(reportBtn, &QPushButton::clicked, this, &AdminPage::onGenerateReportClicked);
    opsLayout->addWidget(reportBtn);

    opsLayout->addStretch();
    middleLayout->addWidget(opsGroup);

    // Account Management
    QGroupBox *mgmtGroup = new QGroupBox("Account Management", m_dashboardWidget);
    mgmtGroup->setStyleSheet(
        "QGroupBox {"
        "   font-size: 16px;"
        "   font-weight: bold;"
        "   color: #e2e8f0;"
        "   border: 1px solid #334155;"
        "   border-radius: 12px;"
        "   margin-top: 16px;"
        "   padding: 20px;"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   left: 16px;"
        "   padding: 0 8px;"
        "}"
    );

    QGridLayout *mgmtLayout = new QGridLayout(mgmtGroup);
    mgmtLayout->setSpacing(12);

    QLabel *accLabel = new QLabel("Account Number", mgmtGroup);
    accLabel->setStyleSheet("color: #94a3b8; font-size: 12px; font-weight: bold;");
    mgmtLayout->addWidget(accLabel, 0, 0, 1, 2);

    m_closeAccountEdit = new QLineEdit(mgmtGroup);
    m_closeAccountEdit->setPlaceholderText("Account to close/adjust");
    mgmtLayout->addWidget(m_closeAccountEdit, 1, 0, 1, 2);

    QLabel *balLabel = new QLabel("New Balance (for adjust)", mgmtGroup);
    balLabel->setStyleSheet("color: #94a3b8; font-size: 12px; font-weight: bold;");
    mgmtLayout->addWidget(balLabel, 2, 0, 1, 2);

    m_adjustAmountSpin = new QDoubleSpinBox(mgmtGroup);
    m_adjustAmountSpin->setRange(0, 999999999);
    m_adjustAmountSpin->setDecimals(2);
    m_adjustAmountSpin->setPrefix("$ ");
    mgmtLayout->addWidget(m_adjustAmountSpin, 3, 0, 1, 2);

    QPushButton *closeBtn = new QPushButton("Close Account", mgmtGroup);
    closeBtn->setObjectName("dangerButton");
    closeBtn->setFixedHeight(40);
    connect(closeBtn, &QPushButton::clicked, this, &AdminPage::onCloseAccountClicked);
    mgmtLayout->addWidget(closeBtn, 4, 0);

    QPushButton *adjustBtn = new QPushButton("Adjust Balance", mgmtGroup);
    adjustBtn->setFixedHeight(40);
    connect(adjustBtn, &QPushButton::clicked, this, &AdminPage::onAdjustBalanceClicked);
    mgmtLayout->addWidget(adjustBtn, 4, 1);

    middleLayout->addWidget(mgmtGroup);

    mainLayout->addLayout(middleLayout);

    // System Log
    QGroupBox *logGroup = new QGroupBox("System Log", m_dashboardWidget);
    logGroup->setStyleSheet(
        "QGroupBox {"
        "   font-size: 16px;"
        "   font-weight: bold;"
        "   color: #e2e8f0;"
        "   border: 1px solid #334155;"
        "   border-radius: 12px;"
        "   margin-top: 16px;"
        "   padding: 16px;"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   left: 16px;"
        "   padding: 0 8px;"
        "}"
    );

    QVBoxLayout *logLayout = new QVBoxLayout(logGroup);

    m_systemLog = new QTextEdit(logGroup);
    m_systemLog->setReadOnly(true);
    m_systemLog->setStyleSheet(
        "QTextEdit {"
        "   background-color: #0f172a;"
        "   color: #94a3b8;"
        "   border: 1px solid #334155;"
        "   border-radius: 8px;"
        "   padding: 12px;"
        "   font-family: 'Consolas', monospace;"
        "   font-size: 12px;"
        "}"
    );
    logLayout->addWidget(m_systemLog);

    mainLayout->addWidget(logGroup);

    m_stack->addWidget(m_dashboardWidget);
}

void AdminPage::refresh()
{
    if (m_bank->isAdminLoggedIn()) {
        updateStats();
        updateLog();
    }
}

void AdminPage::updateStats()
{
    DashboardStats stats = m_bank->getDashboardStats();
    m_statCustomers->setText(QString::number(stats.totalCustomers));
    m_statAccounts->setText(QString::number(stats.totalAccounts));
    m_statSavings->setText(QString::number(stats.savingsCount));
    m_statChecking->setText(QString::number(stats.checkingCount));
    m_statFixed->setText(QString::number(stats.fixedDepositCount));
    m_statAssets->setText(QString("$%1").arg(stats.totalAssets, 0, 'f', 2));
    if (!m_systemLog) return;
    m_systemLog->setPlainText(m_bank->getSystemLog());
    QScrollBar *sb = m_systemLog->verticalScrollBar();
    if (sb) sb->setValue(sb->maximum());
}

void AdminPage::updateLog()
{
    m_systemLog->setPlainText(m_bank->getSystemLog());
    QScrollBar *sb = m_systemLog->verticalScrollBar();
    sb->setValue(sb->maximum());
}

void AdminPage::showDashboard()
{
    m_stack->setCurrentWidget(m_dashboardWidget);
    updateStats();
    updateLog();
}

void AdminPage::showLogin()
{
    m_stack->setCurrentWidget(m_loginWidget);
    m_passwordEdit->clear();
    m_loginStatus->clear();
}

void AdminPage::onLoginClicked()
{
    QString password = m_passwordEdit->text();
    if (m_bank->adminLogin(password)) {
        showDashboard();
    } else {
        m_loginStatus->setText("Invalid password!");
    }
}

void AdminPage::onLogoutClicked()
{
    m_bank->adminLogout();
    showLogin();
}

void AdminPage::onApplyMonthlyClicked()
{
    m_bank->applyMonthlyUpdates();
    updateStats();
}

void AdminPage::onGenerateReportClicked()
{
    QString report = m_bank->generateSystemReport();
    QMessageBox::information(this, "System Report", report);
}

void AdminPage::onCloseAccountClicked()
{
    QString accNum = m_closeAccountEdit->text().trimmed();
    if (accNum.isEmpty()) return;

    QMessageBox::StandardButton reply = QMessageBox::warning(this, "Confirm",
        QString("Are you sure you want to close account %1?").arg(accNum),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        m_bank->forceCloseAccount(accNum);
        m_closeAccountEdit->clear();
        updateStats();
    }
}

void AdminPage::onAdjustBalanceClicked()
{
    QString accNum = m_closeAccountEdit->text().trimmed();
    double newBalance = m_adjustAmountSpin->value();

    if (accNum.isEmpty()) return;

    m_bank->adjustBalance(accNum, newBalance);
    m_closeAccountEdit->clear();
    updateStats();
}

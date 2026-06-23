#include "transactionspage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QGroupBox>

TransactionsPage::TransactionsPage(BankSystemAdapter *bank, QWidget *parent)
    : QWidget(parent)
    , m_bank(bank)
{
    setupUI();
}

void TransactionsPage::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    mainLayout->setSpacing(24);

    // Left panel - Deposit/Withdraw
    QWidget *leftWidget = new QWidget(this);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->setContentsMargins(0, 0, 0, 0);

    QGroupBox *dwGroup = new QGroupBox("Deposit / Withdraw", leftWidget);
    dwGroup->setStyleSheet(
        "QGroupBox {"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "   color: #e2e8f0;"
        "   border: 1px solid #334155;"
        "   border-radius: 12px;"
        "   margin-top: 16px;"
        "   padding: 24px;"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   left: 16px;"
        "   padding: 0 8px;"
        "}"
    );

    QGridLayout *dwGrid = new QGridLayout(dwGroup);
    dwGrid->setSpacing(12);
    dwGrid->setVerticalSpacing(16);

    // Account Number
    QLabel *accLabel = new QLabel("Account Number", dwGroup);
    accLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    dwGrid->addWidget(accLabel, 0, 0, 1, 2);

    m_dwAccountEdit = new QLineEdit(dwGroup);
    m_dwAccountEdit->setPlaceholderText("e.g., ACC100000");
    dwGrid->addWidget(m_dwAccountEdit, 1, 0, 1, 2);

    // Amount
    QLabel *amountLabel = new QLabel("Amount ($)", dwGroup);
    amountLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    dwGrid->addWidget(amountLabel, 2, 0, 1, 2);

    m_dwAmountSpin = new QDoubleSpinBox(dwGroup);
    m_dwAmountSpin->setRange(0.01, 999999999);
    m_dwAmountSpin->setValue(100);
    m_dwAmountSpin->setDecimals(2);
    m_dwAmountSpin->setPrefix("$ ");
    m_dwAmountSpin->setFixedHeight(40);
    dwGrid->addWidget(m_dwAmountSpin, 3, 0, 1, 2);

    // Buttons
    QPushButton *depositBtn = new QPushButton("Deposit", dwGroup);
    depositBtn->setObjectName("successButton");
    depositBtn->setFixedHeight(44);
    connect(depositBtn, &QPushButton::clicked, this, &TransactionsPage::onDepositClicked);
    dwGrid->addWidget(depositBtn, 4, 0);

    QPushButton *withdrawBtn = new QPushButton("Withdraw", dwGroup);
    withdrawBtn->setObjectName("secondaryButton");
    withdrawBtn->setFixedHeight(44);
    connect(withdrawBtn, &QPushButton::clicked, this, &TransactionsPage::onWithdrawClicked);
    dwGrid->addWidget(withdrawBtn, 4, 1);

    dwGrid->setRowStretch(5, 1);

    leftLayout->addWidget(dwGroup);
    mainLayout->addWidget(leftWidget);

    // Right panel - Transfer
    QWidget *rightWidget = new QWidget(this);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(0, 0, 0, 0);

    QGroupBox *transferGroup = new QGroupBox("Transfer", rightWidget);
    transferGroup->setStyleSheet(
        "QGroupBox {"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "   color: #e2e8f0;"
        "   border: 1px solid #334155;"
        "   border-radius: 12px;"
        "   margin-top: 16px;"
        "   padding: 24px;"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   left: 16px;"
        "   padding: 0 8px;"
        "}"
    );

    QGridLayout *tGrid = new QGridLayout(transferGroup);
    tGrid->setSpacing(12);
    tGrid->setVerticalSpacing(16);

    // From Account
    QLabel *fromLabel = new QLabel("From Account", transferGroup);
    fromLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    tGrid->addWidget(fromLabel, 0, 0);

    m_fromAccountEdit = new QLineEdit(transferGroup);
    m_fromAccountEdit->setPlaceholderText("Source account");
    tGrid->addWidget(m_fromAccountEdit, 1, 0);

    // To Account
    QLabel *toLabel = new QLabel("To Account", transferGroup);
    toLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    tGrid->addWidget(toLabel, 2, 0);

    m_toAccountEdit = new QLineEdit(transferGroup);
    m_toAccountEdit->setPlaceholderText("Destination account");
    tGrid->addWidget(m_toAccountEdit, 3, 0);

    // Amount
    QLabel *tAmountLabel = new QLabel("Amount ($)", transferGroup);
    tAmountLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    tGrid->addWidget(tAmountLabel, 4, 0);

    m_transferAmountSpin = new QDoubleSpinBox(transferGroup);
    m_transferAmountSpin->setRange(0.01, 999999999);
    m_transferAmountSpin->setValue(100);
    m_transferAmountSpin->setDecimals(2);
    m_transferAmountSpin->setPrefix("$ ");
    m_transferAmountSpin->setFixedHeight(40);
    tGrid->addWidget(m_transferAmountSpin, 5, 0);

    // Transfer button
    QPushButton *transferBtn = new QPushButton("Transfer", transferGroup);
    transferBtn->setFixedHeight(48);
    connect(transferBtn, &QPushButton::clicked, this, &TransactionsPage::onTransferClicked);
    tGrid->addWidget(transferBtn, 6, 0);

    tGrid->setRowStretch(7, 1);

    rightLayout->addWidget(transferGroup);
    mainLayout->addWidget(rightWidget);
}

void TransactionsPage::onDepositClicked()
{
    QString account = m_dwAccountEdit->text().trimmed();
    double amount = m_dwAmountSpin->value();

    if (account.isEmpty()) return;

    if (m_bank->deposit(account, amount)) {
        m_dwAccountEdit->clear();
        m_dwAmountSpin->setValue(100);
    }
}

void TransactionsPage::onWithdrawClicked()
{
    QString account = m_dwAccountEdit->text().trimmed();
    double amount = m_dwAmountSpin->value();

    if (account.isEmpty()) return;

    if (m_bank->withdraw(account, amount)) {
        m_dwAccountEdit->clear();
        m_dwAmountSpin->setValue(100);
    }
}

void TransactionsPage::onTransferClicked()
{
    QString from = m_fromAccountEdit->text().trimmed();
    QString to = m_toAccountEdit->text().trimmed();
    double amount = m_transferAmountSpin->value();

    if (from.isEmpty() || to.isEmpty()) return;

    if (m_bank->transfer(from, to, amount)) {
        m_fromAccountEdit->clear();
        m_toAccountEdit->clear();
        m_transferAmountSpin->setValue(100);
    }
}

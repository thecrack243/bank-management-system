#include "accountspage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QHeaderView>
#include <QGroupBox>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QTableWidget>
#include <QPushButton>
#include <QMessageBox>

AccountsPage::AccountsPage(BankSystemAdapter *bank, QWidget *parent)
    : QWidget(parent)
    , m_bank(bank)
{
    setupUI();
    refresh();
}

void AccountsPage::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    mainLayout->setSpacing(24);

    // Left panel - Create form
    QWidget *leftWidget = new QWidget(this);
    leftWidget->setFixedWidth(420);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->setContentsMargins(0, 0, 0, 0);

    QGroupBox *formGroup = new QGroupBox("Open Account", leftWidget);
    formGroup->setStyleSheet(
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

    QGridLayout *grid = new QGridLayout(formGroup);
    grid->setSpacing(12);
    grid->setVerticalSpacing(16);

    // Account Type
    QLabel *typeLabel = new QLabel("Account Type", formGroup);
    typeLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    grid->addWidget(typeLabel, 0, 0);

    m_typeCombo = new QComboBox(formGroup);
    m_typeCombo->addItem("Savings");
    m_typeCombo->addItem("Checking");
    m_typeCombo->addItem("Fixed Deposit");
    m_typeCombo->setFixedHeight(40);
    connect(m_typeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AccountsPage::onTypeChanged);
    grid->addWidget(m_typeCombo, 1, 0);

    // Customer ID
    QLabel *custLabel = new QLabel("Customer ID", formGroup);
    custLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    grid->addWidget(custLabel, 2, 0);

    m_customerIDEdit = new QLineEdit(formGroup);
    m_customerIDEdit->setPlaceholderText("e.g., C001");
    grid->addWidget(m_customerIDEdit, 3, 0);

    // Initial Deposit
    QLabel *initialLabel = new QLabel("Initial Deposit ($)", formGroup);
    initialLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    grid->addWidget(initialLabel, 4, 0);

    m_initialSpin = new QDoubleSpinBox(formGroup);
    m_initialSpin->setRange(0, 999999999);
    m_initialSpin->setValue(1000);
    m_initialSpin->setDecimals(2);
    m_initialSpin->setPrefix("$ ");
    m_initialSpin->setFixedHeight(40);
    grid->addWidget(m_initialSpin, 5, 0);

    // Dynamic fields container
    m_dynamicWidget = new QWidget(formGroup);
    QVBoxLayout *dynamicLayout = new QVBoxLayout(m_dynamicWidget);
    dynamicLayout->setContentsMargins(0, 0, 0, 0);
    dynamicLayout->setSpacing(12);

    m_labelDynamic1 = new QLabel("Interest Rate (%)", m_dynamicWidget);
    m_labelDynamic1->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    dynamicLayout->addWidget(m_labelDynamic1);

    m_rateEdit = new QLineEdit(m_dynamicWidget);
    m_rateEdit->setPlaceholderText("2.5");
    m_rateEdit->setText("2.5");
    dynamicLayout->addWidget(m_rateEdit);

    m_labelDynamic2 = new QLabel("Withdrawal Limit", m_dynamicWidget);
    m_labelDynamic2->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    dynamicLayout->addWidget(m_labelDynamic2);

    m_limitSpin = new QSpinBox(m_dynamicWidget);
    m_limitSpin->setRange(1, 100);
    m_limitSpin->setValue(6);
    dynamicLayout->addWidget(m_limitSpin);

    // Hidden fields for other types
    m_overdraftSpin = new QDoubleSpinBox(m_dynamicWidget);
    m_overdraftSpin->setRange(0, 10000);
    m_overdraftSpin->setValue(500);
    m_overdraftSpin->setPrefix("$ ");
    m_overdraftSpin->hide();
    dynamicLayout->addWidget(m_overdraftSpin);

    m_termSpin = new QSpinBox(m_dynamicWidget);
    m_termSpin->setRange(1, 120);
    m_termSpin->setValue(12);
    m_termSpin->setSuffix(" months");
    m_termSpin->hide();
    dynamicLayout->addWidget(m_termSpin);

    grid->addWidget(m_dynamicWidget, 6, 0);

    // Create button
    QPushButton *createBtn = new QPushButton("Open Account", formGroup);
    createBtn->setFixedHeight(48);
    connect(createBtn, &QPushButton::clicked, this, &AccountsPage::onCreateClicked);
    grid->addWidget(createBtn, 7, 0);

    grid->setRowStretch(8, 1);

    leftLayout->addWidget(formGroup);
    mainLayout->addWidget(leftWidget);

    // Right panel - Account list
    QWidget *rightWidget = new QWidget(this);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(16);

    // Search bar
    QHBoxLayout *searchLayout = new QHBoxLayout();
    QLabel *listTitle = new QLabel("All Accounts", rightWidget);
    listTitle->setStyleSheet("color: #e2e8f0; font-size: 18px; font-weight: bold;");
    searchLayout->addWidget(listTitle);
    searchLayout->addStretch();

    m_searchEdit = new QLineEdit(rightWidget);
    m_searchEdit->setPlaceholderText("🔍 Search accounts...");
    m_searchEdit->setFixedWidth(280);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &AccountsPage::onSearchTextChanged);
    searchLayout->addWidget(m_searchEdit);

    rightLayout->addLayout(searchLayout);

    // Table
    m_table = new QTableWidget(rightWidget);
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels(QStringList() << "Account #" << "Type" << "Balance" << "Owner ID" << "Owner Name");
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    rightLayout->addWidget(m_table);

    mainLayout->addWidget(rightWidget, 1);

    // Initialize with Savings fields
    showSavingsFields();
}

void AccountsPage::refresh()
{
    updateTable();
}

void AccountsPage::updateTable()
{
    QVector<AccountInfo> accounts = m_bank->getAllAccounts();

    m_table->setRowCount(accounts.size());

    for (int i = 0; i < accounts.size(); ++i) {
        m_table->setItem(i, 0, new QTableWidgetItem(accounts[i].number));
        m_table->setItem(i, 1, new QTableWidgetItem(accounts[i].type));
        m_table->setItem(i, 2, new QTableWidgetItem(QString("$%1").arg(accounts[i].balance, 0, 'f', 2)));
        m_table->setItem(i, 3, new QTableWidgetItem(accounts[i].ownerID));
        m_table->setItem(i, 4, new QTableWidgetItem(accounts[i].ownerName));
    }
}

void AccountsPage::onTypeChanged(int index)
{
    switch (index) {
    case 0: showSavingsFields(); break;
    case 1: showCheckingFields(); break;
    case 2: showFixedDepositFields(); break;
    }
}

void AccountsPage::showSavingsFields()
{
    m_labelDynamic1->setText("Interest Rate (%)");
    m_rateEdit->setPlaceholderText("2.5");
    m_rateEdit->setText("2.5");
    m_rateEdit->show();

    m_labelDynamic2->setText("Withdrawal Limit");
    m_limitSpin->show();

    m_overdraftSpin->hide();
    m_termSpin->hide();
}

void AccountsPage::showCheckingFields()
{
    m_labelDynamic1->setText("Overdraft Limit ($)");
    m_rateEdit->hide();

    m_labelDynamic2->setText("");
    m_limitSpin->hide();

    m_overdraftSpin->show();
    m_termSpin->hide();
}

void AccountsPage::showFixedDepositFields()
{
    m_labelDynamic1->setText("Interest Rate (%)");
    m_rateEdit->setPlaceholderText("4.5");
    m_rateEdit->setText("4.5");
    m_rateEdit->show();

    m_labelDynamic2->setText("Term (months)");
    m_limitSpin->hide();

    m_overdraftSpin->hide();
    m_termSpin->show();
}

void AccountsPage::onCreateClicked()
{
    QString customerID = m_customerIDEdit->text().trimmed();
    double initial = m_initialSpin->value();

    if (customerID.isEmpty()) {
        return;
    }

    bool success = false;
    int typeIndex = m_typeCombo->currentIndex();

    if (typeIndex == 0) {
        double rate = m_rateEdit->text().toDouble() / 100.0;
        int limit = m_limitSpin->value();
        success = m_bank->createSavingsAccount(customerID, initial, rate, limit);
    } else if (typeIndex == 1) {
        double overdraft = m_overdraftSpin->value();
        success = m_bank->createCheckingAccount(customerID, initial, overdraft);
    } else {
        double rate = m_rateEdit->text().toDouble() / 100.0;
        int term = m_termSpin->value();
        success = m_bank->createFixedDepositAccount(customerID, initial, term, rate);
    }

    if (success) {
        clearForm();
        updateTable();
    }
}

void AccountsPage::onSearchTextChanged(const QString &text)
{
    for (int row = 0; row < m_table->rowCount(); ++row) {
        bool match = false;
        for (int col = 0; col < m_table->columnCount(); ++col) {
            QTableWidgetItem *item = m_table->item(row, col);
            if (item && item->text().contains(text, Qt::CaseInsensitive)) {
                match = true;
                break;
            }
        }
        m_table->setRowHidden(row, !match);
    }
}

void AccountsPage::clearForm()
{
    m_customerIDEdit->clear();
    m_initialSpin->setValue(1000);
    m_rateEdit->setText("2.5");
    m_limitSpin->setValue(6);
    m_overdraftSpin->setValue(500);
    m_termSpin->setValue(12);
}

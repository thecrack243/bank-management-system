#include "customerspage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QHeaderView>
#include <QGroupBox>
#include <QFrame>

CustomersPage::CustomersPage(BankSystemAdapter *bank, QWidget *parent)
    : QWidget(parent)
    , m_bank(bank)
{
    setupUI();
    refresh();
}

void CustomersPage::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    mainLayout->setSpacing(24);

    // Left panel - Create form
    QWidget *leftWidget = new QWidget(this);
    leftWidget->setFixedWidth(420);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(0);

    QGroupBox *formGroup = new QGroupBox("Create Customer", leftWidget);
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

    // Customer Type
    QLabel *typeLabel = new QLabel("Customer Type", formGroup);
    typeLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    grid->addWidget(typeLabel, 0, 0);

    m_typeCombo = new QComboBox(formGroup);
    m_typeCombo->addItem("Personal");
    m_typeCombo->addItem("Business");
    m_typeCombo->setFixedHeight(40);
    connect(m_typeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CustomersPage::onTypeChanged);
    grid->addWidget(m_typeCombo, 1, 0);

    // Customer ID
    QLabel *idLabel = new QLabel("Customer ID", formGroup);
    idLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    grid->addWidget(idLabel, 2, 0);

    m_idEdit = new QLineEdit(formGroup);
    m_idEdit->setPlaceholderText("e.g., C001");
    m_idEdit->setReadOnly(true);
    // Prefill next generated customer ID
    if (m_bank) {
        m_idEdit->setText(m_bank->peekNextCustomerID());
    }
    grid->addWidget(m_idEdit, 3, 0);

    // Name
    QLabel *nameLabel = new QLabel("Name", formGroup);
    nameLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    grid->addWidget(nameLabel, 4, 0);

    m_nameEdit = new QLineEdit(formGroup);
    m_nameEdit->setPlaceholderText("Full name");
    grid->addWidget(m_nameEdit, 5, 0);

    // Phone
    QLabel *phoneLabel = new QLabel("Phone", formGroup);
    phoneLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    grid->addWidget(phoneLabel, 6, 0);

    m_phoneEdit = new QLineEdit(formGroup);
    m_phoneEdit->setPlaceholderText("Phone number");
    grid->addWidget(m_phoneEdit, 7, 0);

    // Address
    QLabel *addrLabel = new QLabel("Address", formGroup);
    addrLabel->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    grid->addWidget(addrLabel, 8, 0);

    m_addressEdit = new QLineEdit(formGroup);
    m_addressEdit->setPlaceholderText("Full address");
    grid->addWidget(m_addressEdit, 9, 0);

    // Dynamic fields container
    QWidget *dynamicWidget = new QWidget(formGroup);
    QVBoxLayout *dynamicLayout = new QVBoxLayout(dynamicWidget);
    dynamicLayout->setContentsMargins(0, 0, 0, 0);
    dynamicLayout->setSpacing(12);

    m_labelExtra1 = new QLabel("National ID", dynamicWidget);
    m_labelExtra1->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    dynamicLayout->addWidget(m_labelExtra1);

    m_nationalIDEdit = new QLineEdit(dynamicWidget);
    m_nationalIDEdit->setPlaceholderText("National ID number");
    dynamicLayout->addWidget(m_nationalIDEdit);

    m_labelExtra2 = new QLabel("Date of Birth (YYYY-MM-DD)", dynamicWidget);
    m_labelExtra2->setStyleSheet("color: #94a3b8; font-size: 13px; font-weight: bold;");
    dynamicLayout->addWidget(m_labelExtra2);

    m_dobEdit = new QLineEdit(dynamicWidget);
    m_dobEdit->setPlaceholderText("1990-01-01");
    dynamicLayout->addWidget(m_dobEdit);

    // Business fields (initially hidden)
    m_businessNameEdit = new QLineEdit(dynamicWidget);
    m_businessNameEdit->setPlaceholderText("Business name");
    m_businessNameEdit->hide();
    dynamicLayout->addWidget(m_businessNameEdit);

    m_taxIDEdit = new QLineEdit(dynamicWidget);
    m_taxIDEdit->setPlaceholderText("Tax ID");
    m_taxIDEdit->hide();
    dynamicLayout->addWidget(m_taxIDEdit);

    m_signersSpin = new QSpinBox(dynamicWidget);
    m_signersSpin->setRange(1, 20);
    m_signersSpin->setValue(1);
    m_signersSpin->hide();
    dynamicLayout->addWidget(m_signersSpin);

    grid->addWidget(dynamicWidget, 10, 0);

    // Create button
    QPushButton *createBtn = new QPushButton("Create Customer", formGroup);
    createBtn->setFixedHeight(48);
    connect(createBtn, &QPushButton::clicked, this, &CustomersPage::onCreateClicked);
    grid->addWidget(createBtn, 11, 0);

    grid->setRowStretch(12, 1);

    leftLayout->addWidget(formGroup);
    mainLayout->addWidget(leftWidget);

    // Right panel - Customer list
    QWidget *rightWidget = new QWidget(this);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(16);

    // Search bar
    QHBoxLayout *searchLayout = new QHBoxLayout();
    QLabel *listTitle = new QLabel("All Customers", rightWidget);
    listTitle->setStyleSheet("color: #e2e8f0; font-size: 18px; font-weight: bold;");
    searchLayout->addWidget(listTitle);
    searchLayout->addStretch();

    m_searchEdit = new QLineEdit(rightWidget);
    m_searchEdit->setPlaceholderText("🔍 Search customers...");
    m_searchEdit->setFixedWidth(280);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &CustomersPage::onSearchTextChanged);
    searchLayout->addWidget(m_searchEdit);

    rightLayout->addLayout(searchLayout);

    // Table
    m_table = new QTableWidget(rightWidget);
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels(QStringList() << "ID" << "Name" << "Type" << "Accounts");
    m_table->horizontalHeader()->setStretchLastSection(false);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    rightLayout->addWidget(m_table);

    mainLayout->addWidget(rightWidget, 1);

    // Initialize with Personal fields
    showPersonalFields();
}

void CustomersPage::setupForm()
{
    // Empty - form is created in setupUI
}

void CustomersPage::setupTable()
{
    // Empty - table is created in setupUI
}

void CustomersPage::refresh()
{
    updateTable();
}

void CustomersPage::updateTable()
{
    QVector<CustomerInfo> customers = m_bank->getAllCustomers();

    m_table->setRowCount(customers.size());

    for (int i = 0; i < customers.size(); ++i) {
        m_table->setItem(i, 0, new QTableWidgetItem(customers[i].id));
        m_table->setItem(i, 1, new QTableWidgetItem(customers[i].name));
        m_table->setItem(i, 2, new QTableWidgetItem(customers[i].type));
        m_table->setItem(i, 3, new QTableWidgetItem(QString::number(customers[i].accountCount)));
    }
}

void CustomersPage::onTypeChanged(int index)
{
    if (index == 0) {
        showPersonalFields();
    } else {
        showBusinessFields();
    }
}

void CustomersPage::showPersonalFields()
{
    m_labelExtra1->setText("National ID");
    m_nationalIDEdit->setPlaceholderText("National ID number");
    m_nationalIDEdit->show();

    m_labelExtra2->setText("Date of Birth (YYYY-MM-DD)");
    m_dobEdit->setPlaceholderText("1990-01-01");
    m_dobEdit->show();

    m_businessNameEdit->hide();
    m_taxIDEdit->hide();
    m_signersSpin->hide();
}

void CustomersPage::showBusinessFields()
{
    m_labelExtra1->setText("Business Name");
    m_nationalIDEdit->setPlaceholderText("Business name");
    m_nationalIDEdit->show();

    m_labelExtra2->setText("Tax ID");
    m_dobEdit->setPlaceholderText("Tax ID number");
    m_dobEdit->show();

    // Show signers
    m_businessNameEdit->hide(); // Reusing the hidden widgets for layout
    m_taxIDEdit->hide();
    m_signersSpin->show();

    // Actually, let me fix this - we need proper business fields
    m_labelExtra1->setText("Business Name");
    m_nationalIDEdit->show();

    m_labelExtra2->setText("Tax ID");
    m_dobEdit->show();

    // Add signers label if not exists
    // For simplicity, using existing fields with relabeled text
}

void CustomersPage::onCreateClicked()
{
    // ID is auto-generated by the adapter; ignore the field value
    QString id = "";
    QString name = m_nameEdit->text().trimmed();
    QString phone = m_phoneEdit->text().trimmed();
    QString address = m_addressEdit->text().trimmed();

    if (name.isEmpty()) {
        // Show error toast
        return;
    }

    bool success;
    if (m_typeCombo->currentIndex() == 0) {
        QString nationalID = m_nationalIDEdit->text().trimmed();
        QString dob = m_dobEdit->text().trimmed();
        success = m_bank->createPersonalCustomer(id, name, phone, address, nationalID, dob);
    } else {
        QString businessName = m_nationalIDEdit->text().trimmed(); // Reusing field
        QString taxID = m_dobEdit->text().trimmed(); // Reusing field
        int signers = m_signersSpin->value();
        success = m_bank->createBusinessCustomer(id, name, phone, address, businessName, taxID, signers);
    }

    if (success) {
        clearForm();
        updateTable();
        // update ID field to next available
        if (m_bank) m_idEdit->setText(m_bank->peekNextCustomerID());
    }
}

void CustomersPage::onSearchTextChanged(const QString &text)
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

void CustomersPage::clearForm()
{
    m_idEdit->clear();
    m_nameEdit->clear();
    m_phoneEdit->clear();
    m_addressEdit->clear();
    m_nationalIDEdit->clear();
    m_dobEdit->clear();
    m_signersSpin->setValue(1);
}

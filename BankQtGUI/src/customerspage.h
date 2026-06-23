#ifndef CUSTOMERSPAGE_H
#define CUSTOMERSPAGE_H

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QSpinBox>
#include <QLabel>
#include "banksystemadapter.h"

class CustomersPage : public QWidget
{
    Q_OBJECT

public:
    explicit CustomersPage(BankSystemAdapter *bank, QWidget *parent = nullptr);
    void refresh();

private slots:
    void onTypeChanged(int index);
    void onCreateClicked();
    void onSearchTextChanged(const QString &text);

private:
    BankSystemAdapter *m_bank;

    // Form fields
    QComboBox *m_typeCombo;
    QLineEdit *m_idEdit;
    QLineEdit *m_nameEdit;
    QLineEdit *m_phoneEdit;
    QLineEdit *m_addressEdit;

    // Personal fields
    QLineEdit *m_nationalIDEdit;
    QLineEdit *m_dobEdit;

    // Business fields
    QLineEdit *m_businessNameEdit;
    QLineEdit *m_taxIDEdit;
    QSpinBox *m_signersSpin;

    // Labels for dynamic fields
    QLabel *m_labelExtra1;
    QLabel *m_labelExtra2;
    QLabel *m_labelExtra3;

    // Table
    QTableWidget *m_table;
    QLineEdit *m_searchEdit;

    void setupUI();
    void setupForm();
    void setupTable();
    void updateTable();
    void clearForm();
    void showPersonalFields();
    void showBusinessFields();
};

#endif // CUSTOMERSPAGE_H

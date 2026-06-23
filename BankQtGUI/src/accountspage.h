#ifndef ACCOUNTSPAGE_H
#define ACCOUNTSPAGE_H

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include "banksystemadapter.h"

class AccountsPage : public QWidget
{
    Q_OBJECT

public:
    explicit AccountsPage(BankSystemAdapter *bank, QWidget *parent = nullptr);
    void refresh();

private slots:
    void onTypeChanged(int index);
    void onCreateClicked();
    void onSearchTextChanged(const QString &text);

private:
    BankSystemAdapter *m_bank;

    // Form fields
    QComboBox *m_typeCombo;
    QLineEdit *m_customerIDEdit;
    QDoubleSpinBox *m_initialSpin;

    // Dynamic fields
    QWidget *m_dynamicWidget;
    QLineEdit *m_rateEdit;
    QSpinBox *m_limitSpin;
    QDoubleSpinBox *m_overdraftSpin;
    QSpinBox *m_termSpin;

    QLabel *m_labelDynamic1;
    QLabel *m_labelDynamic2;

    // Table
    QTableWidget *m_table;
    QLineEdit *m_searchEdit;

    void setupUI();
    void updateTable();
    void clearForm();
    void showSavingsFields();
    void showCheckingFields();
    void showFixedDepositFields();
};

#endif // ACCOUNTSPAGE_H

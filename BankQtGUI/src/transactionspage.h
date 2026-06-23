#ifndef TRANSACTIONSPAGE_H
#define TRANSACTIONSPAGE_H

#include <QWidget>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QPushButton>
#include "banksystemadapter.h"

class TransactionsPage : public QWidget
{
    Q_OBJECT

public:
    explicit TransactionsPage(BankSystemAdapter *bank, QWidget *parent = nullptr);

private slots:
    void onDepositClicked();
    void onWithdrawClicked();
    void onTransferClicked();

private:
    BankSystemAdapter *m_bank;

    // Deposit/Withdraw fields
    QLineEdit *m_dwAccountEdit;
    QDoubleSpinBox *m_dwAmountSpin;

    // Transfer fields
    QLineEdit *m_fromAccountEdit;
    QLineEdit *m_toAccountEdit;
    QDoubleSpinBox *m_transferAmountSpin;

    void setupUI();
};

#endif // TRANSACTIONSPAGE_H

#include "mainwindow.h"
#include <QVBoxLayout>
#include <QCloseEvent>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_bank(new BankSystemAdapter(this))
{
    setupUI();
    connectSignals();

    setWindowTitle("Bank Management System");
    resize(1400, 900);
    setMinimumSize(1200, 700);
}

MainWindow::~MainWindow()
{
    m_bank->saveData();
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Sidebar
    m_sidebar = new Sidebar(this);
    mainLayout->addWidget(m_sidebar);

    // Content area
    m_contentStack = new QStackedWidget(this);
    m_contentStack->setStyleSheet("background-color: #0f1419;");

    // Create pages
    m_dashboard = new DashboardPage(m_bank, m_contentStack);
    m_contentStack->addWidget(m_dashboard);


    m_customers = new CustomersPage(m_bank, m_contentStack);
    m_contentStack->addWidget(m_customers);

    m_accounts = new AccountsPage(m_bank, m_contentStack);
    m_contentStack->addWidget(m_accounts);

    m_transactions = new TransactionsPage(m_bank, m_contentStack);
    m_contentStack->addWidget(m_transactions);

    m_admin = new AdminPage(m_bank, m_contentStack);
    m_contentStack->addWidget(m_admin);

    mainLayout->addWidget(m_contentStack, 1);

    // Toast notification
    m_toast = new Toast(this);

    // Show dashboard by default
    m_contentStack->setCurrentIndex(0);
    m_sidebar->setActivePage(Sidebar::Dashboard);
}

void MainWindow::connectSignals()
{
    // Sidebar navigation
    connect(m_sidebar, &Sidebar::pageSelected, this, &MainWindow::onPageSelected);

    // Bank signals
    connect(m_bank, &BankSystemAdapter::dataChanged, this, &MainWindow::onDataChanged);
    connect(m_bank, &BankSystemAdapter::errorOccurred, this, &MainWindow::onError);
    connect(m_bank, &BankSystemAdapter::successMessage, this, &MainWindow::onSuccess);
    connect(m_bank, &BankSystemAdapter::logMessage, this, &MainWindow::onLogMessage);
}

void MainWindow::onPageSelected(Sidebar::Page page)
{
    m_sidebar->setActivePage(page);

    switch (page) {
    case Sidebar::Dashboard:
        m_contentStack->setCurrentWidget(m_dashboard);
        m_dashboard->refresh();
        break;
    case Sidebar::Customers:
        m_contentStack->setCurrentWidget(m_customers);
        m_customers->refresh();
        break;
    case Sidebar::Accounts:
        m_contentStack->setCurrentWidget(m_accounts);
        m_accounts->refresh();
        break;
    case Sidebar::Transactions:
        m_contentStack->setCurrentWidget(m_transactions);
        break;
    case Sidebar::Admin:
        m_contentStack->setCurrentWidget(m_admin);
        m_admin->refresh();
        break;
    }
}

void MainWindow::onDataChanged()
{
    // Refresh current page
    m_dashboard->refresh();
    m_customers->refresh();
    m_accounts->refresh();
    m_admin->refresh();
}

void MainWindow::onError(const QString &msg)
{
    m_toast->showMessage(msg, Toast::Error, 4000);
}

void MainWindow::onSuccess(const QString &msg)
{
    m_toast->showMessage(msg, Toast::Success, 3000);
}

void MainWindow::onLogMessage(const QString &msg)
{
    // Log is handled internally by AdminPage
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    m_bank->saveData();
    event->accept();
}

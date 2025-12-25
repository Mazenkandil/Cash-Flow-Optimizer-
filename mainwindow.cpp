#include "mainwindow.h"
#include "src/ui_mainwindow.h"
#include "Debt.h"
#include "Person.h"
#include "DebtManager.h"
#include <QMessageBox>
#include <QString>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <iostream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Set table headers
    QStringList headers = {"Debtor", "Creditor", "Amount"};
    ui->transactionsTable->setHorizontalHeaderLabels(headers);

    // Set column properties
    ui->transactionsTable->setColumnWidth(0, 200);
    ui->transactionsTable->setColumnWidth(1, 200);
    ui->transactionsTable->setColumnWidth(2, 150);

    // Make amount column right-aligned for numbers
    ui->transactionsTable->horizontalHeader()->setStretchLastSection(true);

    // Optional: Set table style
    ui->transactionsTable->setAlternatingRowColors(true);
    ui->transactionsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->transactionsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

MainWindow::~MainWindow()
{
    // Delete all dynamically allocated Person objects
    for (size_t i = 0; i < participants.size(); i++) {
        delete participants[i];
    }
    participants.clear();
    delete ui;
}

void MainWindow::updateComboBoxes()
{
    ui->fromComboBox->clear();
    ui->toComboBox->clear();

    for (size_t i = 0; i < participants.size(); i++) {
        Person* p = participants[i];
        ui->fromComboBox->addItem(QString::fromStdString(p->name));
        ui->toComboBox->addItem(QString::fromStdString(p->name));
    }
}

void MainWindow::addDebtToTable(const std::string& from, const std::string& to, double amount)
{
    int row = ui->transactionsTable->rowCount();
    ui->transactionsTable->insertRow(row);

    // Add debtor
    ui->transactionsTable->setItem(row, 0,
                                   new QTableWidgetItem(QString::fromStdString(from)));

    // Add creditor
    ui->transactionsTable->setItem(row, 1,
                                   new QTableWidgetItem(QString::fromStdString(to)));

    // Add amount formatted as dollars
    QTableWidgetItem* amountItem = new QTableWidgetItem(
        QString("$%1").arg(amount, 0, 'f', 2));
    amountItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    ui->transactionsTable->setItem(row, 2, amountItem);

    // Store original debt
    originalDebts.push_back(Transaction{from, to, amount});
}

void MainWindow::updateTransactionsTable(const Vector<Transaction>& transactions)
{
    // Clear existing table
    ui->transactionsTable->setRowCount(0);

    // Add new transactions
    for (size_t i = 0; i < transactions.size(); i++) {
        int row = ui->transactionsTable->rowCount();
        ui->transactionsTable->insertRow(row);

        ui->transactionsTable->setItem(row, 0,
                                       new QTableWidgetItem(QString::fromStdString(transactions[i].from)));

        ui->transactionsTable->setItem(row, 1,
                                       new QTableWidgetItem(QString::fromStdString(transactions[i].to)));

        QTableWidgetItem* amountItem = new QTableWidgetItem(
            QString("$%1").arg(transactions[i].amount, 0, 'f', 2));
        amountItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        ui->transactionsTable->setItem(row, 2, amountItem);
    }
}

void MainWindow::on_addParticipantButton_clicked()
{
    QString name = ui->participantLineEdit->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Participant name cannot be empty.");
        return;
    }

    // Check if participant already exists
    for (size_t i = 0; i < participants.size(); i++) {
        if (participants[i]->name == name.toStdString()) {
            QMessageBox::warning(this, "Input Error", "Participant already exists.");
            return;
        }
    }

    // Create new person
    Person* newPerson = new Person(name.toStdString(), manager);
    participants.push_back(newPerson);

    updateComboBoxes();
    ui->participantLineEdit->clear();

    QMessageBox::information(this, "Success",
                             QString("Participant '%1' added with ID: %2").arg(name).arg(newPerson->id));
}

void MainWindow::on_addDebtButton_clicked()
{
    if (participants.size() < 2) {
        QMessageBox::warning(this, "Input Error",
                             "Need at least 2 participants to add debt.");
        return;
    }

    int fromIdx = ui->fromComboBox->currentIndex();
    int toIdx = ui->toComboBox->currentIndex();

    if (fromIdx < 0 || toIdx < 0 || fromIdx == toIdx) {
        QMessageBox::warning(this, "Input Error",
                             "Select different participants for debtor and creditor.");
        return;
    }

    bool ok = false;
    QString amountText = ui->amountLineEdit->text().trimmed();
    double amount = amountText.toDouble(&ok);

    if (!ok || amount <= 0.0) {
        QMessageBox::warning(this, "Input Error",
                             "Enter a valid positive amount (e.g., 100.50).");
        return;
    }

    try {
        // Get person IDs
        Person* fromPerson = participants[fromIdx];
        Person* toPerson = participants[toIdx];

        // Record debt in manager
        Debt* debt = new Debt(*fromPerson, *toPerson, amount, manager);
        delete debt; // Debt object only updates manager

        // Add to table
        addDebtToTable(fromPerson->name, toPerson->name, amount);

        ui->amountLineEdit->clear();

        // Highlight the new row briefly
        int lastRow = ui->transactionsTable->rowCount() - 1;
        ui->transactionsTable->selectRow(lastRow);

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error",
                              QString("Failed to add debt: %1").arg(e.what()));
    }
}

void MainWindow::on_optimizeButton_clicked()
{
    std::cout << "\n=== OPTIMIZE BUTTON CLICKED ===" << std::endl;

    if (participants.size() < 2) {
        QMessageBox::warning(this, "Error",
                             "Need at least 2 participants to optimize.");
        return;
    }

    try {
        // Get balances
        Vector<double> balances = manager.getNetBalances();
        Vector<std::string> names = manager.getNames();

        // Check if we have data
        if (balances.size() == 0 || names.size() == 0) {
            QMessageBox::warning(this, "No Data",
                                 "No debt data to optimize. Add some debts first.");
            return;
        }

        if (balances.size() != names.size()) {
            QMessageBox::critical(this, "Error",
                                  QString("Data error: %1 balances but %2 names")
                                      .arg(balances.size())
                                      .arg(names.size()));
            return;
        }

        // Clear original debts from table
        originalDebts.clear();

        // Run optimization
        Vector<Transaction> transactions = minimizeCashFlow(balances, names);

        // Update table with optimized transactions
        updateTransactionsTable(transactions);

        if (transactions.size() == 0) {
            QMessageBox::information(this, "Already Settled",
                                     "All debts are already settled. No transactions needed.");
        } else {
            QMessageBox::information(this, "Optimization Complete",
                                     QString("Optimized %1 original debts to %2 transactions!")
                                         .arg(ui->transactionsTable->rowCount() / 2)  // Rough estimate
                                         .arg(transactions.size()));
        }

    } catch (const std::exception& e) {
        std::cout << "EXCEPTION: " << e.what() << std::endl;
        QMessageBox::critical(this, "Error",
                              QString("Optimization failed:\n%1").arg(e.what()));
    }
}
void MainWindow::on_clearDebtsButton_clicked()
{
    // Ask for confirmation
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Clear Debts",
        "Are you sure you want to clear all debts?\n"
        "Participants will be kept.\n"
        "This action cannot be undone.",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        std::cout << "DEBUG: Clearing debts only" << std::endl;

        // Clear debts from manager
        manager = DebtManager();  // Reset the debt manager

        // But we need to re-add all participants to the new manager
        // First, save the current participants
        Vector<std::string> participantNames;
        for (size_t i = 0; i < participants.size(); i++) {
            participantNames.push_back(participants[i]->name);
        }

        // Delete old participants (but keep their names)
        for (size_t i = 0; i < participants.size(); i++) {
            delete participants[i];
        }
        participants.clear();

        // Reset Person counter
        Person::numpersons = 0;

        // Recreate participants with the new manager
        for (size_t i = 0; i < participantNames.size(); i++) {
            Person* newPerson = new Person(participantNames[i], manager);
            participants.push_back(newPerson);
        }

        // Clear debt storage
        originalDebts.clear();

        // Clear UI table
        ui->transactionsTable->setRowCount(0);
        ui->amountLineEdit->clear();

        // Update comboboxes
        updateComboBoxes();

        QMessageBox::information(this, "Cleared",
                                 "All debts have been cleared.\n"
                                 "Participants have been kept.");
    }
}
// Optional: Add clear all function
void MainWindow:: on_clearButton_clicked()
{
    // Ask for confirmation
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Clear All",
        "Clear all participants and debts?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // Clear participants
        for (size_t i = 0; i < participants.size(); i++) {
            delete participants[i];
        }
        participants.clear();

        // Clear debts
        originalDebts.clear();

        // Reset manager
        manager = DebtManager();

        // Clear UI
        ui->transactionsTable->setRowCount(0);
        ui->fromComboBox->clear();
        ui->toComboBox->clear();
        ui->participantLineEdit->clear();
        ui->amountLineEdit->clear();

        QMessageBox::information(this, "Cleared", "All data has been cleared.");
    }
}

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "DebtManager.h"
#include "Person.h"
#include "optimizer.h"
#include "Vector.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addParticipantButton_clicked();
    void on_addDebtButton_clicked();
    void on_optimizeButton_clicked();
    void on_clearButton_clicked();
    void on_clearDebtsButton_clicked();

private:
    Ui::MainWindow *ui;
    DebtManager manager;
    Vector<Person*> participants;
    Vector<Transaction> originalDebts;

    void updateComboBoxes();
    void updateTransactionsTable(const Vector<Transaction>& transactions);
    void addDebtToTable(const std::string& from, const std::string& to, double amount);
};

#endif // MAINWINDOW_H

#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "Vector.h"
#include <string>

struct Transaction {
    std::string from;
    std::string to;
    double amount;
};

int getMaxCredit(Vector<double>& balance);
int getMaxDebit(Vector<double>& balance);
bool allSettled(Vector<double>& balance);
Vector<Transaction> minimizeCashFlow(Vector<double>& balance, Vector<std::string>& names);

#endif

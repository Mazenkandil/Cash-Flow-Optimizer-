#include "optimizer.h"
#include <cmath>
#include <iostream>

static const double EPS = 1e-6;

int getMaxCredit(Vector<double>& balance) {
    int idx = -1;
    double maxVal = -1e9;  // Start with negative infinity
    for (int i = 0; i < balance.size(); i++) {
        if (balance[i] > 0 && balance[i] > maxVal) {  // Only positive balances
            maxVal = balance[i];
            idx = i;
        }
    }
    std::cout << "DEBUG: Max credit at index " << idx << " value " << maxVal << std::endl;
    return idx;
}

int getMaxDebit(Vector<double>& balance) {
    int idx = -1;
    double minVal = 1e9;  // Start with positive infinity
    for (int i = 0; i < balance.size(); i++) {
        if (balance[i] < 0 && balance[i] < minVal) {  // Only negative balances
            minVal = balance[i];
            idx = i;
        }
    }
    std::cout << "DEBUG: Max debit at index " << idx << " value " << minVal << std::endl;
    return idx;
}

bool allSettled(Vector<double>& balance) {
    for (int i = 0; i < balance.size(); i++) {
        if (std::fabs(balance[i]) > EPS) return false;
    }
    return true;
}

Vector<Transaction> minimizeCashFlow(Vector<double>& balance, Vector<std::string>& names) {
    std::cout << "\n=== DEBUG: minimizeCashFlow() ===" << std::endl;
    std::cout << "Number of people: " << balance.size() << std::endl;

    // Print initial balances
    std::cout << "Initial balances:" << std::endl;
    for (int i = 0; i < balance.size(); i++) {
        std::cout << "  " << names[i] << ": $" << balance[i] << std::endl;
    }

    // Check if all balances are zero
    bool allZero = true;
    for (int i = 0; i < balance.size(); i++) {
        if (fabs(balance[i]) > 0.01) {
            allZero = false;
        }
    }

    if (allZero) {
        std::cout << "All balances are already zero!" << std::endl;
        return Vector<Transaction>();
    }

    Vector<Transaction> result;
    int iteration = 0;

    while (!allSettled(balance)) {
        iteration++;
        std::cout << "\nIteration " << iteration << ":" << std::endl;

        int cred = getMaxCredit(balance);
        int debt = getMaxDebit(balance);

        std::cout << "  Max creditor: " << (cred >= 0 ? names[cred] : "none")
                  << " ($" << (cred >= 0 ? balance[cred] : 0) << ")" << std::endl;
        std::cout << "  Max debtor: " << (debt >= 0 ? names[debt] : "none")
                  << " ($" << (debt >= 0 ? balance[debt] : 0) << ")" << std::endl;

        if (cred == -1 || debt == -1) {
            std::cout << "  Cannot find creditor or debtor, breaking." << std::endl;
            break;
        }

        double amount = std::min(balance[cred], -balance[debt]);
        std::cout << "  Transfer amount: $" << amount << std::endl;

        if (amount <= EPS) {
            std::cout << "  Amount too small, breaking." << std::endl;
            break;
        }

        Transaction t{names[debt], names[cred], amount};
        result.push_back(t);
        std::cout << "  Transaction: " << names[debt] << " -> " << names[cred]
                  << " $" << amount << std::endl;

        balance[cred] -= amount;
        balance[debt] += amount;

        std::cout << "  New balances:" << std::endl;
        std::cout << "    " << names[debt] << ": $" << balance[debt] << std::endl;
        std::cout << "    " << names[cred] << ": $" << balance[cred] << std::endl;
    }

    std::cout << "\nGenerated " << result.size() << " transactions" << std::endl;
    std::cout << "=== END DEBUG ===\n" << std::endl;

    return result;
}

#include "Debt.h"
#include "Person.h"
#include "DebtManager.h"

Debt::Debt(Person& from, Person& to, double amount, DebtManager& manager) {
    manager.record_debt(from.id, to.id, amount);
}

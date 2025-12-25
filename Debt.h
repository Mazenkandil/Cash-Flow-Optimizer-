#ifndef DEBT_HPP
#define DEBT_HPP

class Person;
class DebtManager;

class Debt {
public:
    Debt(Person& from, Person& to, double amount, DebtManager& manager);
};

#endif

#ifndef PERSON_HPP
#define PERSON_HPP

#include <string>
#include "optimizer.h"

class DebtManager;

class Person {
public:
    std::string name;
    int id;
    static int numpersons;

    Person(const std::string& name, DebtManager& manager);
};

#endif

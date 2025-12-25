#include "Person.h"
#include "DebtManager.h"
#include <iostream>

int Person::numpersons = 0;

Person::Person(const std::string& name, DebtManager& manager)
    : name(name) {
    numpersons++;
    this->id = numpersons;

    std::cout << "DEBUG: Creating Person '" << name << "' with ID: " << id
              << " (numpersons=" << numpersons << ")" << std::endl;
    manager.add_person(name);
}

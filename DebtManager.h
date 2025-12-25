#ifndef DEBTMANAGER_HPP
#define DEBTMANAGER_HPP

#include "Vector.h"
#include <string>
#include <utility>

class Person;

using Edge = std::pair<int, double>;

class DebtManager {
private:
    Vector<Vector<Edge>> weighted_graph;
    int num_people;
    Vector<std::string> idToName;

public:
    DebtManager();

    void add_person(const std::string& name);
    void record_debt(int from_id, int to_id, double amount);
    void print_graph() const;
    void print_debug_info() const;  // Add this

    double calculate_net_position(const Person& p) const;
    Vector<double> getNetBalances() const;
    Vector<std::string> getNames() const;
};

#endif

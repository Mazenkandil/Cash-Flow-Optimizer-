#include "DebtManager.h"
#include "Person.h"
#include <iostream>
#include "Vector.h"

DebtManager::DebtManager() : num_people(0) {
    weighted_graph.push_back(Vector<Edge>());  // Index 0
    idToName.push_back("");  // Index 0 unused
    std::cout << "DEBUG: DebtManager initialized" << std::endl;
}

void DebtManager::add_person(const std::string& name) {
    num_people++;
    std::cout << "DEBUG: Adding person '" << name << "' with ID=" << num_people << std::endl;

    // Add new vector for this person's debts
    weighted_graph.push_back(Vector<Edge>());

    // Store the name
    idToName.push_back(name);

    std::cout << "  weighted_graph size: " << weighted_graph.size() << std::endl;
    std::cout << "  idToName size: " << idToName.size() << std::endl;
}

void DebtManager::record_debt(int from_id, int to_id, double amount) {
    std::cout << "DEBUG: Recording debt: " << from_id << " -> " << to_id << " $" << amount << std::endl;

    if (from_id <= 0 || from_id > num_people) {
        std::cout << "ERROR: Invalid from_id " << from_id << ", num_people=" << num_people << std::endl;
        return;
    }
    if (to_id <= 0 || to_id > num_people) {
        std::cout << "ERROR: Invalid to_id " << to_id << ", num_people=" << num_people << std::endl;
        return;
    }

    // Add debt to the graph
    weighted_graph[from_id].push_back(Edge(to_id, amount));

    std::cout << "  Successfully recorded debt" << std::endl;
}

Vector<double> DebtManager::getNetBalances() const {
    std::cout << "\nDEBUG: getNetBalances called" << std::endl;
    std::cout << "  num_people = " << num_people << std::endl;

    Vector<double> balances(num_people);  // Create vector with num_people elements

    // Initialize all to 0
    for (int i = 0; i < num_people; i++) {
        balances[i] = 0.0;
    }

    // Calculate balances from graph
    for (int person_id = 1; person_id <= num_people; person_id++) {
        const Vector<Edge>& debts = weighted_graph[person_id];
        for (int j = 0; j < debts.size(); j++) {
            int to_id = debts[j].first;
            double amount = debts[j].second;

            // person_id owes money (negative)
            balances[person_id - 1] -= amount;
            // to_id receives money (positive)
            balances[to_id - 1] += amount;
        }
    }

    // Print balances for debugging
    std::cout << "  Balances calculated:" << std::endl;
    for (int i = 0; i < balances.size(); i++) {
        std::cout << "    Person " << (i+1) << " (" << idToName[i+1] << "): " << balances[i] << std::endl;
    }

    return balances;
}

Vector<std::string> DebtManager::getNames() const {
    std::cout << "\nDEBUG: getNames called" << std::endl;
    std::cout << "  num_people = " << num_people << std::endl;
    std::cout << "  idToName size = " << idToName.size() << std::endl;

    Vector<std::string> names;

    // Start from 1 because index 0 is unused
    for (int i = 1; i <= num_people; i++) {
        if (i < idToName.size()) {
            names.push_back(idToName[i]);
            std::cout << "  Added: " << idToName[i] << std::endl;
        } else {
            std::cout << "  ERROR: Missing name for ID " << i << std::endl;
            names.push_back("Unknown");
        }
    }

    std::cout << "  Returning " << names.size() << " names" << std::endl;
    return names;
}

void DebtManager::print_debug_info() const {
    std::cout << "\n=== DEBT MANAGER DEBUG ===" << std::endl;
    std::cout << "Total people: " << num_people << std::endl;
    std::cout << "Names stored:" << std::endl;
    for (int i = 1; i <= num_people; i++) {
        if (i < idToName.size()) {
            std::cout << "  ID " << i << ": " << idToName[i] << std::endl;
        }
    }

    std::cout << "\nDebt graph:" << std::endl;
    for (int i = 1; i <= num_people; i++) {
        if (!weighted_graph[i].empty()) {
            std::cout << "  Person " << i << " (" << idToName[i] << ") owes:" << std::endl;
            for (int j = 0; j < weighted_graph[i].size(); j++) {
                std::cout << "    -> Person " << weighted_graph[i][j].first
                          << " (" << idToName[weighted_graph[i][j].first]
                          << "): $" << weighted_graph[i][j].second << std::endl;
            }
        }
    }
    std::cout << "=========================\n" << std::endl;
}

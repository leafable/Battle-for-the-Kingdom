//
// Created by leafy on 12/1/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_EXCEPTIONS_H
#define BATTLE_FOR_THE_KINGDOM_EXCEPTIONS_H
#include <string>
#include <stdexcept>

using namespace std;

class OutOfBoundsException : public runtime_error {
public:
    OutOfBoundsException(const string &message) : runtime_error(message) {}
};

class MaxInventoryException : public runtime_error {
public:
    MaxInventoryException() : runtime_error("Inventory is full!") {}
};


#endif //BATTLE_FOR_THE_KINGDOM_EXCEPTIONS_H

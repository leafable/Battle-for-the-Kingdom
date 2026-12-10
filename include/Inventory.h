//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_INVENTORY_H
#define BATTLE_FOR_THE_KINGDOM_INVENTORY_H
#include <string>
#include <vector>

//#include "Item.h"

struct Item {
    Item(std::string in) : itemName(in){};
    //'std::string itemName = "potion";
    std::string itemName;

    std::string getName() {
        return itemName;
    }
};


class Inventory {
    public:
    Inventory(std::string n);

    void transfer(std::vector<Inventory> recipient);

    std::string getName(Item i);

private:
    std::vector<Item> items;
    std::string itemName;
    int index;


};


#endif //BATTLE_FOR_THE_KINGDOM_INVENTORY_H

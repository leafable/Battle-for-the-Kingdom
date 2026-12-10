//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_INVENTORY_H
#define BATTLE_FOR_THE_KINGDOM_INVENTORY_H
#include <string>
#include <vector>

class Character;

struct Item {
    Item() {
        std::string itemName;
    }

    std::string itemName;

    std::string getName() {
        return itemName;
    }
};

struct Potion:Item {
    Potion() : Item() {}
};

class Inventory {
    public:
    Inventory() = default;

    Inventory(std::string n);

    void itemsPush(Item item);

    void transfer(std::vector<Inventory> recipient);

    void useItem(Character &c);

    std::string getName(Item i);

    std::vector<Item> getItems();

    bool isEmpty();

private:
    std::vector<Item> items;
    std::string itemName;
    int index;
};


#endif //BATTLE_FOR_THE_KINGDOM_INVENTORY_H

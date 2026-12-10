//
// Created by leafy on 11/19/2026.
//

#include "../include/Inventory.h"

#include "Player.h"
#include "Character.h"

Inventory::Inventory(std::string n) {
    if (n == "Archer" || n == "Warrior") {
        items = std::vector<Item>();
        items.emplace_back();
        index = 1;
    }
    else if (n == "Mage") {
        items = std::vector<Item>();
        index = 0;
    }
}

void Inventory::itemsPush(Item item) {
    items.push_back(item);
}

void Inventory::transfer(vector<Inventory> recipient) {

    //Moving the object
    recipient.push_back(std::move(this[index-1]));

    //Erasing the location in the vector
    this->items.erase(this->items.begin() + (index-1));
}

void Inventory::useItem(Character& c) {
    if (!items.empty()) {
        items.pop_back();
        c.setCurrentHealth(c.getCurrentHealth()+30);
    }
    else {
        cout << "Inventory is empty!" << endl;
    }
}

string Inventory::getName(Item i){
    return i.getName();
}

vector<Item> Inventory::getItems() {
    return items;
}

bool Inventory::isEmpty() {
    return items.empty();
}
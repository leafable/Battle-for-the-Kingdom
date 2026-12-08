//
// Created by leafy on 11/19/2026.
//

#include "../include/Inventory.h"

#include "Player.h"

Inventory::Inventory(std::string n) {
    if (n == "Archer" || n == "Warrior") {
        items = std::vector<Item>();
        items.emplace_back("Potion");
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

void Inventory::useItem(vector<Inventory> player) {



}

string Inventory::getName(Item i){
    return i.getName();
}
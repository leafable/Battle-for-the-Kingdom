//
// Created by leafy on 11/19/2026.
//

#include "../include/Inventory.h"

#include "Player.h"
#include "Character.h"

void Inventory::itemsPush(unique_ptr<Item> item) {
    items.push_back(std::move(item));
}

void Inventory::transfer(Inventory &recipient, const int index) {

    //Moving the object
    recipient.itemsPush(std::move(this->getItems()[index]));

    //Erasing the location in the vector
    this->items.erase(items.begin() + index);
}

void Inventory::useItem(Character& c, const int i) {
    if (!items.empty()) {
        if (items[i]->isPotion()) {
            c.setCurrentHealth(c.getCurrentHealth() + items[i]->getHealAmount());
            items.erase(items.begin() + i);
        }
    }
    else {
        cout << "Inventory is empty!" << endl << endl;
    }
}

// string Inventory::getName(Item i){
//     return i.getName();
// }

vector<unique_ptr<Item>> &Inventory::getItems() {
    return items;
}

bool Inventory::isEmpty() {
    return items.empty();
}
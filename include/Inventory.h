//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_INVENTORY_H
#define BATTLE_FOR_THE_KINGDOM_INVENTORY_H
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Character;

struct Item {
    Item(std::string name) : itemName(std::move(name)) {}
    virtual ~Item() = default;
    std::string itemName;
    virtual bool isPotion() const {return false;}
    virtual int getHealAmount() const {return 0;}
};

struct Potion : Item {
    Potion() : Item("Potion"), healAmount(30) {}
    bool isPotion() const override {return true;}
    int getHealAmount() const override {return healAmount;}
    int healAmount;
};

class Inventory {
    public:
    Inventory() = default;
    void itemsPush(std::unique_ptr<Item> item);
    void transfer(Inventory& recipient, int index);
    void useItem(Character &c, int i);
    // std::string getName(Item i);
    std::vector<std::unique_ptr<Item>> &getItems();
    bool isEmpty();

private:
    std::vector<std::unique_ptr<Item>> items;
    // std::string itemName;
    // int index;
};


#endif //BATTLE_FOR_THE_KINGDOM_INVENTORY_H

//
// Created by leafy on 11/19/2026.
//

#include "Warrior.h"
#include <iomanip>

#include "OutOfBoundsException.h"

Warrior::Warrior(const int playerID) {
    type = "Warrior";
    maxMovement = 3;
    maxHealth = 100;
    currentHealth = maxHealth;
    damage = 20;
    range = 3;
    this->playerID = playerID;
    coords = playerID % 2 == 0 ? Point{0, 0} : Point{5, 7};
    inventory = Inventory("Warrior");
}

void Warrior::attack(const Map& map, const vector<Player> &players) {

}

void Warrior::specialAbility(const Map &map, vector<Player> &players) {

}

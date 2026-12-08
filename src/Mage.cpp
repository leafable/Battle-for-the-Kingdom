//
// Created by leafy on 11/19/2026.
//

#include "Mage.h"
#include <iomanip>

#include "OutOfBoundsException.h"

Mage::Mage(const int playerID) {
    type = "Mage";
    maxMovement = 2;
    maxHealth = 60;
    currentHealth = maxHealth;
    damage = 30;
    range = 3;
    this->playerID = playerID;
    coords = playerID % 2 == 0 ? Point{2, 0} : Point{7, 7};
    healAmount = 20;
}

void Mage::attack(const Map& map, const vector<Player> &players) {
    cout << endl << "   ^" << endl << "    W" << endl << "< A   D >" << endl << "    S" << endl << "    v" << endl;
    

}

void Mage::specialAbility(const Map &map, vector<Player> &players) {

}
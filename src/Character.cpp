//
// Created by leafy on 11/19/2026.
//

#include "../include/Character.h"

#include <limits>

#include "Archer.h"
#include "Mage.h"
#include "Map.h"
#include "Exceptions.h"
#include "Player.h"
#include "Warrior.h"
#include "Inventory.h"

Character::Character(const string &type, const int damage, const int range, const int maxHealth, const int maxMovement, const int numPotions, const int playerID) : type(type), damage(damage), range(range), maxHealth(maxHealth), currentHealth(maxHealth), maxMovement(maxMovement), numPotions(numPotions), playerID(playerID), defenseFlag(false), defenseMultiplier(.75) {
}

Point Character::getCoords() const {
    return coords;
}

void Character::setCoords(const Point &coords) {
    this->coords = coords;
}

int Character::getMaxMovement() const {
    return maxMovement;
}

string Character::getType() const {
    return type;
}

int Character::getCurrentHealth() const {
    return currentHealth;
}

int Character::getMaxHealth() const {
    return maxHealth;
}

int Character::getDamage() const {
    return damage;
}

// bool Character::getAlive() const {
//     return alive;
// }

void Character::setCurrentHealth(const int newCurrentHealth) {
    if (newCurrentHealth <= 0) {
        currentHealth = 0;
        // alive = false;
    } else if (newCurrentHealth >= maxHealth) {
        currentHealth = maxHealth;
    } else {
        currentHealth = newCurrentHealth;
    }
}

void Character::setMaxHealth(const int newMaxHealth) {
    if (newMaxHealth <= 0) {
        maxHealth = 0;
        currentHealth = 0;
        // alive = false;
    } else if (newMaxHealth < currentHealth) {
        maxHealth = newMaxHealth;
        currentHealth = newMaxHealth;
    } else {
        maxHealth = newMaxHealth;
    }
}

bool Character::defend() {
    if (defenseFlag) {
        cout << "Defense is already active!" << endl << endl;
        return true;
    }
    if (getShieldFlag()) {
        cout << "Shield is already active!" << endl << endl;
        return true;
    }
    defenseFlag = true;
    return false;
}

int Character::getPlayerId() const {
    return playerID;
}

void Character::hurt(int dmg, Player &player) {
    if (defenseFlag) {
        dmg *= defenseMultiplier;
        defenseFlag = false;
    }
    cout << "Your attack hit Player " << getPlayerId() << "'s " << getType() << " and dealt " << dmg << " damage!" << endl;
    setCurrentHealth(getCurrentHealth() - dmg > 0 ? getCurrentHealth() - dmg : 0);
    if (getCurrentHealth() <= 0) {
        cout << "Player " << getPlayerId() << "'s " << getType() << " has been eliminated!" << endl;
        // setAlive(false);
        player.eliminateCharacter(getCoords());
    }
    cout << endl;
}

Inventory &Character::getInventory() {
    return inventory;
}

// void Character::addInventory(const Item &item) {
//     inventory.itemsPush(item);
// }

Point Character::getDirection() {
    bool flag{};
    char direction{};
    do {
        if (!cin || flag) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            flag = false;
            cout << "Error: Invalid direction!" << endl;
        }

        cout << "Direction: ";
        cin >> direction;
        direction = static_cast<char>(toupper(direction));

        if (direction != 'W' && direction != 'A' && direction != 'S' && direction != 'D') {
            flag = true;
        }

    } while (!cin || flag);

    // W = {0, 1}, A = {-1, 0}, S = {0, -1}, D = {1, 0}
    const Point increment = {direction == 'A' || direction == 'D' ? (direction == 'A' ? -1 : 1) : 0,
        direction == 'W' || direction == 'S' ? (direction == 'S' ? 1 : -1) : 0};

    return increment;
}

void Character::disableDefense() {
    defenseFlag = false;
}

void Character::decrementCooldowns() {

}

bool Character::getShieldFlag() const {
    return false;
}

// void Character::setAlive(bool alive) {
//     this->alive = alive;
// }

// double Character::getDefense(){
//     return defense;
// }

// double Character::getCriticalAttackChance(){
//     return criticalAttackChance;
// }

// double Character::getRegen(){
//     return regen;
// }

// void Character::setRegen(double newRegen){
//     regen = newRegen;
// }

// void Character::setDamage(double newAttack){
//     damage = newAttack;
// }

// void Character::setDefense(double newDefense){
//     defense = newDefense;
// }

// void Character::setCriticalAttackChance(double newCriticalAttackChance){
//     criticalAttackChance = newCriticalAttackChance;
// }

// void Character::setCriticalDamage(double newCriticalAttack){
//     criticalDamage = newCriticalAttack;
// }

// void Character::hurt(Character& enemy){
//     random_device rd;
//     mt19937 gen(rd());
//     uniform_int_distribution<> dist(0,1);
//     double critChance = dist(gen);
//     if(critChance <= criticalAttackChance){
//         if(enemy.getDefense() >= (damage*criticalDamage)){
//             cout << "0 damage done" << endl;
//         }else{
//             enemy.setCurrentHealth(enemy.getCurrentHealth() + enemy.getDefense()
//                                    - (damage*criticalDamage));
//             cout << ((damage*criticalDamage) - enemy.getDefense()) <<
//                     " damage done" << endl;
//         }
//     }else{
//         if(enemy.getDefense() >= damage){
//             cout << "0 damage done" << endl;
//         }else{
//             enemy.setCurrentHealth(enemy.getCurrentHealth() + enemy.getDefense()
//                                    - damage);
//             cout << (damage - enemy.getDefense()) << " damage done" << endl;
//         }
//     }
// }

// const vector<unique_ptr<Character> > &Character::getCharacters() const {
//     return characters;
// }
//
// void Character::addCharacter(unique_ptr<Character> character) {
//     characters.push_back(std::move(character));
// }
// }
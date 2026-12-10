//
// Created by leafy on 11/19/2026.
//

#include "../include/Character.h"

Character::Character() : inventory("") {
    type = "";
    maxMovement = 0;
    maxHealth = 0;
    currentHealth = maxHealth;
    damage = 0;
    range = 0;
    playerID = 0;
    alive = false;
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

double Character::getCurrentHealth() const {
    return currentHealth;
}

double Character::getMaxHealth() const {
    return maxHealth;
}

// double Character::getRegen(){
//     return regen;
// }

int Character::getDamage() const {
    return damage;
}

// double Character::getDefense(){
//     return defense;
// }

// double Character::getCriticalAttackChance(){
//     return criticalAttackChance;
// }

bool Character::getAlive() const {
    return alive;
}

void Character::setCurrentHealth(const double newCurrentHealth) {
    if (newCurrentHealth <= 0) {
        currentHealth = 0;
        alive = false;
    } else if (newCurrentHealth >= maxHealth) {
        currentHealth = maxHealth;
    } else {
        currentHealth = newCurrentHealth;
    }
}

void Character::setMaxHealth(const double newMaxHealth) {
    if (newMaxHealth <= 0) {
        maxHealth = 0;
        currentHealth = 0;
        alive = false;
    } else if (newMaxHealth < currentHealth) {
        maxHealth = newMaxHealth;
        currentHealth = newMaxHealth;
    } else {
        maxHealth = newMaxHealth;
    }
}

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

void Character::setAlive(bool alive) {
    this->alive = alive;
}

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

int Character::getPlayerId() const {
    return playerID;
}

void Character::hurt(const int dmg) {
    cout << "Your attack hit Player " << getPlayerId() << "'s " << getType() << " and dealt " << dmg << " damage!" << endl;
    setCurrentHealth(getCurrentHealth() - dmg > 0 ? getCurrentHealth() - dmg : 0);
    if (getCurrentHealth() == 0) {
        cout << "Player " << getPlayerId() << "'s " << getType() << " has been eliminated!" << endl;
        setAlive(false);
    }
}

Inventory Character::getInventory() {
    return inventory;
}

// void Character::addInventory(Item item) {
//     inventory.push_back(item);
// }

char Character::getDirection(const Map& map){
    cout << endl << "   ^" << endl << "    W" << endl << "< A   D >" << endl << "    S" << endl << "    v" << endl;

    bool flag{};
    char direction{};
    do {
        if (!cin || flag) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Invalid direction!" << endl;
        }

        cout << "Direction: ";
        cin >> direction;
        direction = static_cast<char>(toupper(direction));

        if (direction != 'W' && direction != 'A' && direction != 'S' && direction != 'D') {
            flag = true;
        }

    } while (!cin || flag);
    return direction;
}

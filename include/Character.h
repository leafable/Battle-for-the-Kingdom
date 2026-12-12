//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_CHARACTER_H
#define BATTLE_FOR_THE_KINGDOM_CHARACTER_H

#include <iostream>
#include <memory>
#include <vector>
#include "Inventory.h"
#include "Point.h"

using namespace std;

class Player;
class Map;

class Character {
protected:
    // Character's x and y position on the map
    Point coords{};
    // The maximum amount of movements that a character can make in one turn
    int maxMovement;
    // Name of the character, used to differentiate between characters
    string type;
    // The amount of health a character has left
    int currentHealth;
    // The max health a character can have, stops the character from just
    // receiving healing for 20 turns and having an ungodly amount of hp
    int maxHealth;
    // Attack power of the character, used to determine how much health an
    // opposing character loses when this character attacks
    int damage;
    // Normal range of the character's attacks
    int range;
    // Used to determine if the character is alive, if the character is dead
    // then this will stop the character from receiving healing and coming back
    // from the dead
    // bool alive;
    // Who the character belongs to
    int playerID;
    // // Vector of characters
    // vector<unique_ptr<Character>> characters;
    bool defenseFlag;
    double defenseMultiplier;
    Inventory inventory{};
    int numPotions;

public:
    Character(const string &type, int damage, int range, int maxHealth, int maxMovement, int numPotions, int playerID);
    virtual ~Character() = default;
    Point getCoords() const;
    void setCoords(const Point &coords);
    int getMaxMovement() const;
    string getType() const;
    int getCurrentHealth() const;
    void setCurrentHealth(int newCurrentHealth);
    int getMaxHealth() const;
    void setMaxHealth(int newMaxHealth);
    int getDamage() const;
    // bool getAlive() const;
    // void setAlive(bool alive);
    virtual void attack(const Map& map, vector<Player> &players) = 0;
    virtual bool specialAbility(const Map &grid, vector<Player> &players) = 0;
    bool defend();
    int getPlayerId() const;
    virtual void hurt(int dmg, Player &player);
    static Point getDirection();
    virtual void disableDefense();
    virtual void decrementCooldowns();
    Inventory &getInventory();
    virtual bool isArcher() const = 0;
    virtual bool isMage() const = 0;
    virtual bool isWarrior() const = 0;
    virtual bool getShieldFlag() const;
    // const vector<unique_ptr<Character>> &getCharacters() const;
    // void addCharacter(unique_ptr<Character> character);
};


#endif //BATTLE_FOR_THE_KINGDOM_CHARACTER_H

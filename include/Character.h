//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_CHARACTER_H
#define BATTLE_FOR_THE_KINGDOM_CHARACTER_H

#include <iostream>
#include <string>
#include <random>
using namespace std;

class Character{
    private:
    int x;  //characters x position on the map
    int y;  //characters y position on the map
    int maxMovement;  //the maximum amount of movements that a character can make
                      //in one turn
    string name;  //name of the character, used to differentiate between characters
    double currentHealth;  //the amount of health a character has left
    double maxHealth;  //the max health a character can have, stops the character
                       //from just recieving healing for 20 turns and having an 
                       //ungodly amount of hp
    double regen;   //the amount of health a character regains each turn
    double attack;  //attack power of the character, used to determine how much 
                    //health an opposing character loses when this character attacks
    double defense; //defense value of the character, used to represent armor or
                    //maybe a magic shield, it is used to mitigate incoming damage
    double criticalAttackChance;  //the chance that an attack deals a multiplied
                                  //amount of damage
    double criticalAttack;  //the multiplier of damage that occurs randomly
    bool alive; //used to determine if the character is alive, if the character is
                //dead then this will stop the character from recieving healing and
                //coming back from the dead
    public:
    Character();
    Character(int x, int y, string name, int maxMovement, double currentHealth,
              double maxHealth, double regen, double attack, double defense, 
              double criticalAttackChance, double criticalAttack);
    Character()~;
    virtual int getX();
    int getY();
    int getMaxMovement();
    string getName();
    double getCurrentHealth();
    double getMaxHealth();
    double getRegen();
    double getAttack();
    double getDefense();
    double getCriticalAttackChance();
    double getCriticalAttack();
    bool getAlive();
    void setX(int newX);
    void setY(int newY);
    void setCurrentHealth(double newCurrentHealth);
    void setMaxHealth(double newMaxHealth);
    void setRegen(double newRegen);
    void setAttack(double newAttack);
    void setDefense(double newDefense);
    void setCriticalAttackChance(double newCriticalAttackChance);
    void setCriticalAttack(double newCriticalAttack);
    void setAlive(bool alive);
    void attack(Character& enemy);
}


#endif //BATTLE_FOR_THE_KINGDOM_CHARACTER_H

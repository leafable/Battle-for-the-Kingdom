//
// Created by leafy on 11/19/2026.
//

#include "../include/Character.h"

    Character::Character(){
        x = 0;
        y = 0;
        name = "";
        maxMovement = 2;
        currentHealth = 100;
        maxHealth = 100;
        regen = 5;
        attack = 20;
        defense = 5;
        criticalAttackChance = 0.05;
        criticalAttack = 1.5;
        alive = true;

    }

    Character::Character(int x, int y, string name, int maxMovement, 
                         double currentHealth, double maxHealth, double regen, 
                         double attack, double defense, double criticalAttackChance, 
                         double criticalAttack)
    {
        this->x = x;
        this->y = y;
        this->name = name;
        this->maxMovement = maxMovement;
        this->currentHealth = currentHealth;
        this->maxHealth = maxHealth;
        this->regen = regen;
        this->attack = attack;
        this->defense = defense;
        this->criticalAttackChance = criticalAttackChance;
        this->criticalAttack = criticalAttack;
        alive = true;
    }

    Character::Character()~{}

    int Character::getX(){
        return x;
    }

    int Character::getY(){
        return y;
    }

    int Character::getMaxMovement(){
        return maxMovement;
    }

    string Character::getName(){
        return name;
    }

    double Character::getCurrentHealth(){
        return currentHealth;
    }

    double Character::getMaxHealth(){
        return maxHealth;
    }

    double Character::getRegen(){
        return regen;
    }

    double Character::getAttack(){
        return attack;
    }

    double Character::getDefense(){
        return defense;
    }

    double Character::getCriticalAttackChance(){
        return criticalAttackChance;
    }

    double Character::getCriticalAttack(){
        return criticalAttack;
    }

    bool Character::getAlive(){
        return alive;
    }

    void Character::setX(int newX){
        x = newX;
    }

    void Character::setY(int newY){
        y = newY;
    }

    void Character::setCurrentHealth(double newCurrentHealth){
        if(newCurrentHealth <= 0){
            currentHealth = 0;
            alive = false;
        }else if(newCurrentHealth >= maxHealth){
            currentHealth = maxHealth;
        }else{
            currentHealth = newCurrentHealth;
        }
    }

    void Character::setMaxHealth(double newMaxHealth){
        if(newMaxHealth <= 0){
            maxHealth = 0;
            currentHealth = 0;
            alive = false;
        }else if(newCurrentHealth < currentHealth){
            maxHealth = newMaxHealth;
            currentHealth = newMaxHealth;
        }else{
            maxHealth = newMaxHealth;
        }
    }

    void Character::setRegen(double newRegen){
        regen = newRegen;
    }

    void Character::setAttack(double newAttack){
        attack = newAttack;
    }

    void Character::setDefense(double newDefense){
        defense = newDefense;
    }

    void Character::setCriticalAttackChance(double newCriticalAttackChance){
        criticalAttackChance = newCriticalAttackChance;
    }

    void Character::setCriticalAttack(double newCriticalAttack){
        criticalAttack = newCriticalAttack;
    }

    void Character::setAlive(bool alive){
        this->alive = alive;
    }

    virtual void attack(Character& enemy){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dist(0,1);
        double critChance = dist(gen);
        if(critChance <= criticalAttackChance){
            if(enemy.getDefense() >= (attack*criticalAttack)){
                cout << "0 damage done" << endl;
            }else{
                enemy.setCurrentHealth(enemy.getCurrentHealth() + enemy.getDefense()
                                       - (attack*criticalAttack));
                cout << ((attack*criticalAttack) - enemy.getDefense()) << 
                        " damage done" << endl;
            }
        }else{
            if(enemy.getDefense() >= attack){
                cout << "0 damage done" << endl;
            }else{
                enemy.setCurrentHealth(enemy.getCurrentHealth() + enemy.getDefense()
                                       - attack);
                cout << (attack - enemy.getDefense()) << " damage done" << endl;
            }
        }
    }
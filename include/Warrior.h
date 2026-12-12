//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_WARRIOR_H
#define BATTLE_FOR_THE_KINGDOM_WARRIOR_H

#include "Character.h"
#include "Map.h"

class Warrior : public Character {
private:
    double shieldMultiplier;
    bool shieldFlag;
public:
    Warrior(int playerID);
    void attack(const Map &map, vector<Player> &players) override;
    bool specialAbility(const Map &map, vector<Player> &players) override;
    void hurt(int dmg, Player &player) override;
    bool isArcher() const override;
    bool isMage() const override;
    bool isWarrior() const override;
    void disableDefense() override;
    bool getShieldFlag() const override;
};


#endif //BATTLE_FOR_THE_KINGDOM_WARRIOR_H

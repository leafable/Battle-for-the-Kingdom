//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_WARRIOR_H
#define BATTLE_FOR_THE_KINGDOM_WARRIOR_H

#include "Character.h"
#include "Map.h"

class Warrior : public Character {
private:
    double shieldDamageReduction;
    bool shieldActiveFlag;
public:
    Warrior(int playerID);
    void attack(const Map &map, const vector<Player> &players) override;
    void specialAbility(const Map &map, vector<Player> &players) override;
    void turnOffShield();
    double getShieldDamageReduction();
};


#endif //BATTLE_FOR_THE_KINGDOM_WARRIOR_H

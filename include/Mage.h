//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_MAGE_H
#define BATTLE_FOR_THE_KINGDOM_MAGE_H

#include "Character.h"
#include "Map.h"

class Mage : public Character {
private:
    int healAmount;
    int healsLeft;
public:
    Mage(int playerID);
    void attack(const Map &map, vector<Player> &players) override;
    bool specialAbility(const Map &map, vector<Player> &players) override;
    bool isArcher() const override;
    bool isMage() const override;
    bool isWarrior() const override;
};


#endif //BATTLE_FOR_THE_KINGDOM_MAGE_H

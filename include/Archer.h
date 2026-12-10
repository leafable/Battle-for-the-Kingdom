//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_ARCHER_H
#define BATTLE_FOR_THE_KINGDOM_ARCHER_H
#include <vector>
#include "Character.h"

class Map;
class Player;

using namespace std;

class Archer : public Character {
private:
    int specialDamage;
    int powerShotCooldown;
public:
    Archer(int playerID);
    void attack(const Map& map, const vector<Player> &players) override;
    void specialAbility(const Map &grid, vector<Player> &players) override;
};


#endif //BATTLE_FOR_THE_KINGDOM_ARCHER_H

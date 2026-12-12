//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_SYSTEM_H
#define BATTLE_FOR_THE_KINGDOM_SYSTEM_H
#include <random>
#include "Obstacles.h"
#include "Map.h"
#include "PlayerManager.h"

using namespace std;

class System {
private:
    mt19937 seed;
    static int randomSeed;
    static constexpr int defaultNumObstacles = 5;

    Obstacles obstacles;
    Map map;
    PlayerManager players;
public:
    System();
    void runProcess();
    void printMap();
    static int getSelection(int min, int max);
    static int getSelection(int min, int max, const string &text, const string &error);
};


#endif //BATTLE_FOR_THE_KINGDOM_SYSTEM_H

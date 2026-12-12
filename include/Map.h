//
// Created by leafy on 11/19/2026.
//

#ifndef BATTLE_FOR_THE_KINGDOM_MAP_H
#define BATTLE_FOR_THE_KINGDOM_MAP_H
#include <memory>
#include <string>
#include <vector>
#include "Point.h"

using namespace std;

class Character;
class Obstacles;
class Player;

class Map {
private:
    vector<vector<char>> map;
    int size;
public:
    Map(const vector<Point>& obstacles);
    vector<string> getMapStr(const vector<Player> &players) const;
    vector<vector<char>> getMap(const vector<Player> &players) const;
    int getMapSize() const;
};


#endif //BATTLE_FOR_THE_KINGDOM_MAP_H

//
// Created by admin on 11/30/26.
//

#ifndef P3_PLAYERMANAGER_H
#define P3_PLAYERMANAGER_H

#include <vector>
#include "Player.h"
#include "Point.h"

class Map;

class PlayerManager {
public:
    PlayerManager();
    void nextTurn(const Map &map);
    virtual ~PlayerManager() = default;
    bool isWin() const;
    const std::vector<Player>& getPlayers() const;
    int getTurns() const;
    int getCurrentPlayerID() const;

private:
    // Map& map;
    std::vector<Player> players;
    // Player p1;
    // Player p2;
    int turn;
    bool win;
    bool validMove(Point location, const Point &increment, const vector<vector<char>> &map, int steps);
    static void displayActions(const Character &character);
    void displayCharacters(const Player& player);
    void moveMenu(Character &character, const Map &map);
    bool transferMenu(Character &character);
    bool usePotionMenu(Character &character);
    std::vector<Point> bfsSearch(const std::vector<std::vector<char>> &grid, Point a, Point b, int maxSteps);
    bool validPoint(int x, int y, const Map &map);
};


#endif //P3_PLAYERMANAGER_H

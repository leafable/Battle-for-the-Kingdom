//
// Created by admin on 11/30/26.
//

#ifndef P3_PLAYERMANAGER_H
#define P3_PLAYERMANAGER_H
#include <vector>

#include "Player.h"

struct Point {
    int x, y;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }
};


class PlayerManager {
    public:
    PlayerManager();

    void displayMoveMenu(Player& player);

    static void displayMainMenu();

    bool validMoveTwo(int xo, int yo, int x, int y);

    std::vector<Point> bfsSearch(const std::vector<std::vector<char>> &grid, Point a, Point b, int maxSteps);

    bool validMoveThree(int xo, int yo, int x, int y);

    bool validPoint(int x, int y);

    void moveMenu(Player& player);

    void attackMenu(Player& player);

    void attack(Player &player, int n);


    virtual ~PlayerManager() = default;

    void getPlayerInput();
    void setWin();
    bool isWin() const;

    private:
    std::vector <Player*> players;
    Player p1;
    Player p2;
    int turn;
    bool p1Turn;
    bool win;
};


#endif //P3_PLAYERMANAGER_H

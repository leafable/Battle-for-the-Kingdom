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
    PlayerManager(int n);

    void displayMoveMenu(Player& player, Map& map);

    static void displayMainMenu();

    bool validMoveTwo(int xo, int yo, int x, int y);

    std::vector<Point> bfsSearch(const std::vector<std::vector<char>> &grid, Point a, Point b, int maxSteps);

    bool validMoveThree(int xo, int yo, int x, int y);

    bool validPoint(int x, int y, const Map &map);

    void moveMenu(const Player &player, const Map &map);

    void attackMenu(Player &player, const Map &map);

    int chooseCharacter(Player &player);

    int chooseCharacterSpecial(Player &player);

    bool upDownMoves(Character &c, Point t);

    bool transferItem(Character &c, Point t);

    void transferMenu(Player &player);

    bool upDownMoves(Character &c, Point t);

    bool transferItem(Character &c, Point t);

    void transferMenu(Player &player);

    void attack(Player &player, int n);


    virtual ~PlayerManager() = default;

    void usePotionMenu(Player &player);

    void defendMenu(Player &player);

    void specialAbilityMenu(Player &player, Map &map);

    void getPlayerInput(Map &map);
    void setWin();
    bool isWin() const;

    const std::vector<Player>& getPlayers() const;

    private:
    // Map& map;
    std::vector<Player> players;
    // Player p1;
    // Player p2;
    int turn;
    bool p1Turn;
    bool win;
};


#endif //P3_PLAYERMANAGER_H

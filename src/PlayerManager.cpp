//
// Created by admin on 11/30/26.
//

#include "PlayerManager.h"
#include <algorithm>
#include <iostream>
#include <queue>
#include "Character.h"
#include "Player.h"
#include "Map.h"

using namespace std;

PlayerManager::PlayerManager() {
    players.emplace_back(1);
    players.emplace_back(2);
    win = false;
    turn = 0;
    p1Turn = true;
}

void PlayerManager::displayMoveMenu(Player& player) {

    std::cout << "Would you like to move a character: " << std::endl;
    std::cout << "0. Skip character movement " << std::endl;

    for (int i = 0; i < player.getCharacters().size(); ++i) {
        std::cout << (i + 1) << ". " << player.getCharacters()[i]->getType() << std::endl;
    }

    // if (turn%2 == 1) {
    //     for (int i = 0; i < p1.getCharacters().size(); ++i) {
    //         std::cout << (i + 1) << ". " << p1.getCharacters()[i]->name << std::endl;
    //     }
    // }
    // else {
    //     for (int i = 0; i < p2.getCharacters().size(); ++i) {
    //         std::cout << (i + 1) << ". " << p2.getCharacters()[i]->name << std::endl;
    //     }
    //
    // }
}

void PlayerManager::displayMainMenu() {
    std::cout << "Choose an action: " << std::endl;
    std::cout << "1. Move" << std::endl;
    std::cout << "2. Attack " << std::endl;
    std::cout << "3. Special Ability " << std::endl;
    std::cout << "4. Use Potion " << std::endl;
    std::cout << "5. Transfer Item " << std::endl;
    std::cout << "6. Defend " << std::endl;
    std::cout << "7. Pass " << std::endl;
    std::cout << "0. Quit " << std::endl;
}

bool PlayerManager::validMoveTwo(int xo, int yo, int x, int y) {

    //check if the point is in bounds
    if (x < 0 || x > 9 || y < 0 || y > 9) {
        return false;
    }

    int dx = abs(x - xo);
    int dy = abs(y - yo);

    if ((dx+dy >= 2)) {
        return false;
    }

    return true;
}

//bfs function
std::vector<Point> PlayerManager::bfsSearch (const std::vector<std::vector<char>>& grid,
    Point a, Point b, int maxSteps) {

    int r = 8;
    int c = 8;

    vector<vector<bool>> visited(r, vector<bool>(c, false));
    vector<vector<Point>> parent(r, vector<Point>(c, {-1, -1}));

    queue<pair<Point, int>> q;

    q.push({a, 0});
    visited[a.x][a.y] = true;

    //vectors to replicated movement a 4 directions
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    bool found = false;

    while (!q.empty()) {
        pair<Point, int> frontItem = q.front();
        Point curr = frontItem.first;
        const int steps = frontItem.second;

        q.pop();

        if (curr == b) {
            found = true;
            break;
        }

        if (steps >= maxSteps)
            continue;

        for (int i = 0; i < 4; i++) {
            int tempX = curr.x + dx[i];
            int tempY = curr.y + dy[i];

            if (tempX < 0 || tempX >= r || tempY < 0 || tempY >= c)
                continue;

            if (grid[tempX][tempY] != '.')
                continue;

            visited[tempX][tempY] = true;
            parent[tempX][tempY] = curr;
            q.push({{tempX, tempY}, steps+1});
        }
    }

    vector<Point> path;

    if (found) {
        for (Point temp = b; temp != Point{-1, -1}; temp = parent[temp.x][temp.y]) {
            path.push_back(temp);
        }

        reverse(path.begin(), path.end());
    }

    return path;
}

bool PlayerManager::validMoveThree(int xo, int yo, int x, int y) {

    //check if the point is in bounds
    if (x < 0 || x > 9 || y < 0 || y > 9) {
        return false;
    }

    int dx = abs(x - xo);
    int dy = abs(y - yo);

    if ((dx+dy >= 3)) {
        return false;
    }

    return true;
}


void PlayerManager::moveMenu(const Player &player, const Map &map) {

    //get initial user input
    int i;
    std::cin >> i;

    int num = player.getCharacters().size();

    // if (turn%2 == 1) {
    //     num = p1.getCharacters().size();
    // }
    // else {
    //     num = p2.getCharacters().size();
    // }


    //check for valid input
    while (i <= 0 || i >= num) {
        std::cout << "Invalid. Enter a number from 0 to " << num << " : " << std::endl;
        std::cin >> i;
    }

    Character* current = player.getCharacters()[i].get();

    // if (turn%2 == 1) {
    //     current = p1.getCharacters()[i];
    //     //type = current.getType();
    // }
    // else {
    //     current = p2.getCharacters()[i];
    //     //type = current.getType();
    // }


    string type = current->getType();
    int steps = current->getMaxMovement();
    Point a = {current->getCoords().x, current->getCoords().y};

    int x = -1;
    int y = -1;
    vector<vector<char>> grid = map.getMap(players);
    bool pathExists = false;
    vector<Point> path;


    do {
        std::cout << "Enter a valid x coordinate: " << std::endl;
        std::cin >> x;
        std::cout << "Enter a valid y coordinate: " << std::endl;
        std::cin >> y;
    } while (!validPoint(x, y, map));

    Point b = Point{x, y};

    while (path.empty()) {
        path = bfsSearch(grid, a, b, steps);
    }



    // player.getCharacters()[i].move(b);

    // if (i >= 0 && i <= num) {
    //     if (turn%2 == 1) {
    //         p1.getCharacters()[i].move(x, y);
    //     }
    //     else {
    //         p2.getCharacters()[i].move(x, y);
    //     }
    // }


    // if (turn%2 == 1) {
    //     std::cout << "Enter the character you wish to move: " << std::endl;
    //     //std::cout << "(Enter x to return)" << std::endl;
    //     for (int i = 0; i < p1->getCharacters().size(); i++) {
    //         //p1->getCharacters().
    //     }
    // }
    // else {
    //     std::cout << "Enter the character you wish to move: " << std::endl;
    //     for (int i = 0; i < p2->getCharacters().size(); i++) {
    //         //p2->getCharacters().
    //     }
    // }

}

void PlayerManager::attackMenu(Player& player) {

    std::cout << "Choose the one of your characters to perform attack: " << std::endl;
    //std::cout << "0. Return to previous menu " << std::endl;

    int n = player.getCharacters().size();

    for (int i = 0; i < n; ++i) {
        std::cout << (i + 1) << ". " << player.getCharacters()[i]->getType() << std::endl;
    }

    int j = -1;

    while (j < 0 && j >= n) {
        std::cout << "Enter a number from 0 to " << n << ": " << std::endl;
        std::cin >> j;
    }

    attack(player, n);
}

void PlayerManager::attack(Player& player, int n) {

    

}

void PlayerManager::getPlayerInput(const Map &map) {

    while (!win) {
        turn++;

        Player* currentPlayer;


        if (turn%2 == 1) {
            currentPlayer = &players[0];
        }
        else {
            currentPlayer = &players[1];
        }

        displayMoveMenu(*currentPlayer);

        moveMenu(*currentPlayer, map);

        displayMainMenu();

        //get user input for second menu
        int i;
        std::cin >> i;

        //check for valid input
        while (i <= 0 || i >= 6) {
            std::cout << "Invalid. Enter a number from 0 to 6: " << std::endl;
            std::cin >> i;
        }

        switch (i) {
            case 1:
                // attackMenu(currentPlayer);
                break;
            case 2:
                // specialAbility(currentPlayer);
                break;
            case 3:
                // usePotion(currentPlayer);
                break;
            case 4:
                // transferItem(currentPlayer);
                break;
            case 5:
                // defend(currentPlayer);
                break;
            case 6:
                cout << "Turn was skipped!" << std::endl;
                break;
            case 0:
                return;
        }
    }

    if (turn%2 == 1) {
        std::cout << "Player 1 wins!" << std::endl;
    }
    else {
        std::cout << "Player 2 wins!" << std::endl;
    }
}

void PlayerManager::setWin() {
    win = true;
}

bool PlayerManager::isWin() const {
    return win;
}

const vector<Player>& PlayerManager::getPlayers() const {
    return players;
}

bool PlayerManager::validPoint(int x, int y, const Map &map) {
    if (x < map.getMapSize() && y < map.getMapSize() && x >= 0 && y >= 0) {
        return true;
    }
    return false;
}
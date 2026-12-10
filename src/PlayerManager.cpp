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
#include "Obstacles.h"

using namespace std;

PlayerManager::PlayerManager(int n) {
    //map = Map(Obstacles(n));
    for (int i = 0; i < n; i++) {
        players.emplace_back(i + 1);
    }
    win = false;
    turn = 0;
    p1Turn = true;
}

void PlayerManager::displayMoveMenu(Player& player, Map& map) {

    std::cout << "Would you like to move a character: " << std::endl;
    std::cout << "0. Skip character movement " << std::endl;

    for (int i = 0; i < player.getCharacters().size(); ++i) {
        std::cout << (i + 1) << ". " << player.getCharacters()[i]->getType() << std::endl;
    }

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

    //vectors to replicate movement a 4 directions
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


    //check for valid input
    while (i <= 0 || i >= num) {
        std::cout << "Invalid. Enter a number from 0 to " << num << ": " << std::endl;
        std::cin >> i;
    }

    Character* current = player.getCharacters()[i].get();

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

}

void PlayerManager::attackMenu(Player& player, const Map& map) {

    std::cout << "Choose one of your characters to perform attack: " << std::endl;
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

    player.getCharacters()[n]->attack(map, players);
    //attack(player, n);
}

// void PlayerManager::attack(Player& player, int n) {
//
//     if (player.getCharacters()[n]->getType() == "Archer") {
//
//     }
//     else {
//         if (upDownMoves(player.getCharacters()[n], )) {}
//     }
//
// }

//void PlayerManager::validTransfer()

int PlayerManager::chooseCharacter (Player& player) {
    std::cout << "Choose one of your characters: " << std::endl;

    int n = player.getCharacters().size();

    for (int i = 0; i < n; ++i) {
        std::cout << (i + 1) << ". " << player.getCharacters()[i]->getType() << std::endl;
    }

    int j = -1;

    while (j < 0 && j >= n) {
        std::cout << "Enter a number from 0 to " << n << ": " << std::endl;
        std::cin >> j;
    }

    return j;
}

int PlayerManager::chooseCharacterSpecial (Player& player) {
    std::cout << "Choose one of your characters: " << std::endl;

    int n = player.getCharacters().size();

    for (int i = 0; i < n; ++i) {
        std::cout << (i + 1) << ". " << player.getCharacters()[i]->getType() << " - ";

        if (player.getCharacters()[i]->getType() == "Archer") {
            std::cout << "Power Shot" << std::endl;
        }
        else if (player.getCharacters()[i]->getType() == "Mage") {
            std::cout << "Heal" << std::endl;

        }
        else if (player.getCharacters()[i]->getType() == "Warrior") {
            std::cout << "Shield" << std::endl;
        }


    }

    int j = -1;

    while (j < 0 && j >= n) {
        std::cout << "Enter a number from 0 to " << n << ": " << std::endl;
        std::cin >> j;
    }

    return j;
}

bool PlayerManager::upDownMoves(Character& c, Point t) {

    Point g = c.getCoords();
    int x0 = g.x;
    int y0 = g.y;

    int x1 = t.x;
    int y1 = t.y;

    //check horizontal neighbors
    if (x0 == (x1-1) || x0 == (x1+1) && y0 == y1) {

        return true;
    }
    //check vertical neighbors
    else if (y0 == (y1-1) || y0 == (y1+1) && x0 == x1) {

        return true;
    }
    else {
        return false;
    }
}

bool PlayerManager::transferItem(Character& c, Point t) {

    Point g = c.getCoords();
    int x0 = g.x;
    int y0 = g.y;

    int x1 = t.x;
    int y1 = t.y;


    //need to finish implementation here

    //check horizontal neighbors
    if (x0 == (x1-1) || x0 == (x1+1) && y0 == y1) {

        return true;
    }
    //check vertical neighbors
    else if (y0 == (y1-1) || y0 == (y1+1) && x0 == x1) {

        return true;
    }
    else {
        return false;
    }
}

void PlayerManager::transferMenu(Player& player) {

    int i = chooseCharacter(player);
    int input;


    //this will give issues if there is no inventory and for the user getting back to the main menu
    if (player.getCharacters()[i]->getInventory().isEmpty()) {
        std::cout << "No inventory available!" << std::endl;
        std::cout << "0. Choose another character" << std::endl;
        cin >> input;

        //We will keep looping until user picks a character with items in inventory
        while (input == 0) {
            i = chooseCharacter(player);
        }
    }
    else {
        vector<Item> v = player.getCharacters()[i]->getInventory().getItems();
        for (int j = 0; j < v.size(); ++j) {
            cout << (j+1) << ". " << v[j].getName() << ": " << std::endl;
        }

        int in;

        cin >> in;

        while (in < 1 || in > v.size()) {
            std::cout << "Invalid. Enter an item number from 1 to " << v.size() << ": " << std::endl;
            std::cin >> in;
        }

    }
}

void PlayerManager::usePotionMenu(Player& player) {
    //ask for user input to get the character
    int i = chooseCharacter(player);
    int input;
    int in;

    //this will give issues if there is no inventory and for the user getting back to the main menu
    //we are checking if the chosen character has any inventory items
    //and if the player has full health
    if (player.getCharacters()[i]->getInventory().isEmpty() ||
        player.getCharacters()[i]->getCurrentHealth() == 100) {
        std::cout << "No usable inventory available!" << std::endl;
        std::cout << "0. Choose another character" << std::endl;

        cin >> input;

        //We will keep looping until user picks a character with items in inventory
        while (input == 0) {
            i = chooseCharacter(player);
        }
    }
    //here the character does have items in inventory
    else {
        vector<Item> v = player.getCharacters()[i]->getInventory().getItems();

        //loop to display the items
        for (int j = 0; j < v.size(); ++j) {
            cout << (j+1) << ". " << v[j].getName() << std::endl;
        }

        //get initial user input
        cin >> in;

        //verify input is valid, if invalid ask again
        while (in < 1 || in > v.size()) {
            std::cout << "Invalid. Enter an item number from 1 to " << v.size() << " : " << std::endl;
            std::cin >> in;
        }

        //call the function to use the potion and remove potion from vector
        player.getCharacters()[i]->getInventory().useItem(*player.getCharacters()[i]);

    }
}

void PlayerManager::defendMenu(Player& player) {

    int i = chooseCharacter(player);

    //player.getCharacters()[i]->defend();
}

void PlayerManager::specialAbilityMenu(Player& player, Map& map) {

    int i = chooseCharacterSpecial(player);

    player.getCharacters()[i]->specialAbility(map, players);
}

void PlayerManager::getPlayerInput(Map &map) {

    while (!win) {
        turn++;

        Player* currentPlayer;


        if (turn%2 == 1) {
            currentPlayer = &players[0];
        }
        else {
            currentPlayer = &players[1];
        }

        displayMoveMenu(*currentPlayer, map);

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
                attackMenu(*currentPlayer, map);
                break;
            case 2:
                specialAbilityMenu(*currentPlayer, map);
                break;
            case 3:
                usePotionMenu(*currentPlayer);
                break;
            case 4:
                transferMenu(*currentPlayer);
                break;
            case 5:
                defendMenu(*currentPlayer);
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
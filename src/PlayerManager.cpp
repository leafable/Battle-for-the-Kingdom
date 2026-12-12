//
// Created by admin on 11/30/26.
//

#include "PlayerManager.h"
#include <algorithm>
#include <iostream>
#include <queue>
#include "Character.h"
#include "Exceptions.h"
#include "Player.h"
#include "Map.h"
#include "System.h"

using namespace std;

PlayerManager::PlayerManager() {
    players.emplace_back(1);
    players.emplace_back(2);
    win = false;
    turn = 1;
}

void PlayerManager::nextTurn(const Map &map) {
    Player *currentPlayer;
    if (turn % 2 == 1) {
        currentPlayer = &players[0];
    } else {
        currentPlayer = &players[1];
    }

    displayCharacters(*currentPlayer);
    const int input = System::getSelection(0, currentPlayer->getCharacters().size() + 1);

    if (input == currentPlayer->getCharacters().size() + 1) {
        turn++;
        return;
    }
    if (input == 0) {
        cout << "Exiting..." << endl;
        exit(0);
    }

    for (const auto& player : players) {
        for (const auto& character : player.getCharacters()) {
            character->decrementCooldowns();
        }
    }

    currentPlayer->getCharacters()[input - 1]->disableDefense();

    int repeatTurn{};
    int actionSelection{};

    moveMenu(*currentPlayer->getCharacters()[input - 1], map);

    do {
        //get user input for second menu
        displayActions(*currentPlayer->getCharacters()[input - 1]);
        actionSelection = System::getSelection(0, 6);

        repeatTurn = 0;

        switch (actionSelection) {
            case 1:
                currentPlayer->getCharacters()[input - 1]->attack(map, players);
                break;
            case 2:
                repeatTurn = currentPlayer->getCharacters()[input - 1]->specialAbility(map, players);
                break;
            case 3:
                repeatTurn = usePotionMenu(*currentPlayer->getCharacters()[input - 1]);
                break;
            case 4:
                repeatTurn = transferMenu(*currentPlayer->getCharacters()[input - 1]);
                break;
            case 5:
                repeatTurn = currentPlayer->getCharacters()[input - 1]->defend();
                break;
            case 6:
                cout << "Turn was skipped!" << std::endl << std::endl;
                break;
            case 0:
                cout << "Exiting..." << endl << endl;
                exit(0);
            default:
                cout << "Error: Invalid input!" << endl << endl;
        }
    } while (repeatTurn);

    for (const auto& player : players) {
        if (player.getCharacters().empty()) {
            win = true;
            return;
        }
    }

    turn++;
}

void PlayerManager::displayActions(const Character &character) {

    string special;
    if (character.isWarrior()) {
        special = "Shield";
    }
    else if (character.isArcher()) {
        special = "Power Shot";
    }
    else if (character.isMage()) {
        special = "Heal";
    }
    else {
        special = "Special Ability";
    }

    std::cout << "Choose an action: " << std::endl;
    std::cout << "1. Attack" << std::endl;
    std::cout << "2. " << special << std::endl;
    std::cout << "3. Use Potion" << std::endl;
    std::cout << "4. Transfer Item" << std::endl;
    std::cout << "5. Defend" << std::endl;
    std::cout << "6. Skip Turn" << std::endl;
    std::cout << "0. Quit" << std::endl;
}

void PlayerManager::displayCharacters(const Player &player) {
    std::cout << "Select a character: " << std::endl;

    int i;
    for (i = 0; i < player.getCharacters().size(); ++i) {
        std::cout << (i + 1) << ". " << player.getCharacters()[i]->getType() << " (HP: " << player.getCharacters()[i]->
                getCurrentHealth() << "/" << player.getCharacters()[i]->getMaxHealth() << ")" << std::endl;
    }

    std::cout << ++i << ". Skip Turn" << std::endl;
    std::cout << "0. Quit" << std::endl;
}

void PlayerManager::moveMenu(Character &character, const Map &map) {
    string type = character.getType();
    const int steps = character.getMaxMovement();
    const Point a = {character.getCoords().x, character.getCoords().y};

    const vector<vector<char> > grid = map.getMap(players);

    cout << "Select a movement style:" << endl;
    cout << "1. WASD" << endl;
    cout << "2. Coordinates" << endl;
    const int style = System::getSelection(1, 2);

    if (style == 1) {
        Point increment{};
        int numSteps;
        bool flag{};
        do {
            if (flag) {
                cout << "Error: Invalid movement!" << endl << endl;
                flag = false;
            }

            numSteps = System::getSelection(0, character.getMaxMovement(), "Number of steps: ", "Error: Invalid number of steps!");
            if (numSteps) {
                increment = Character::getDirection();
            }

            if (!validMove(character.getCoords(), increment, map.getMap(players), numSteps)) {
                flag = true;
            }
        } while (flag);

        if (!flag) {
            character.setCoords(Point{character.getCoords().x + numSteps * increment.x, character.getCoords().y + numSteps * increment.y});
        }
    }
    else if (style == 2) {
        bool flag{};
        int x{};
        int y{};
        do {
            if (!cin || flag) {
                flag = false;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: Invalid coordinates!" << endl;
            }

            std::cout << "Enter a valid x coordinate: ";
            cin >> x;
            std::cout << "Enter a valid y coordinate: ";
            cin >> y;

            const Point b = Point{x, y};

            vector<Point> path = bfsSearch(grid, a, b, steps);

            if ((!validPoint(x, y, map) || path.empty()) && b != character.getCoords()) {
                flag = true;
            }
        } while (!cin || flag);

        character.setCoords(Point{x, y});
    }
}

bool PlayerManager::transferMenu(Character &character) {
    //this will give issues if there is no inventory and for the user getting back to the main menu
    if (character.getInventory().isEmpty()) {
        std::cout << "Inventory is empty!" << std::endl << std::endl;
        return true;
    }

    for (int i = 0; const auto& item : character.getInventory().getItems()) {
        cout << ++i << ". " << item->itemName << ": " << std::endl;
    }

    const int itemIndex = System::getSelection(1, character.getInventory().getItems().size());

    for (const auto& player : players) {
        if (player.getId() == character.getPlayerId()) {
            vector<Character*> charactersInRadius{};
            for (int i = 0; const auto& target : player.getCharacters()) {
                if (target->getCoords() == Point{character.getCoords().x - 1, character.getCoords().y} ||
                    target->getCoords() == Point{character.getCoords().x + 1, character.getCoords().y} ||
                    target->getCoords() == Point{character.getCoords().x, character.getCoords().y - 1} ||
                    target->getCoords() == Point{character.getCoords().x, character.getCoords().y + 1}) {
                    cout << ++i << ". " << target->getType() << endl;
                    charactersInRadius.push_back(target.get());
                    }
            }
            if (!charactersInRadius.empty()) {
                const int recipientIndex = System::getSelection(1, charactersInRadius.size());
                try {
                    if (charactersInRadius[recipientIndex - 1]->getInventory().getItems().size() >= 3) {
                        throw MaxInventoryException();
                    }
                    character.getInventory().transfer(charactersInRadius[recipientIndex - 1]->getInventory(), itemIndex - 1);
                }
                catch (const MaxInventoryException& e) {
                    cout << e.what() << endl << endl;
                    return true;
                }
            }
            else {
                cout << "No characters nearby!" << endl << endl;
                return true;
            }
            break;
        }
    }
    return false;
}

bool PlayerManager::usePotionMenu(Character &character) {
    //this will give issues if there is no inventory and for the user getting back to the main menu
    //we are checking if the chosen character has any inventory items
    //and if the player has full health
    if (character.getInventory().isEmpty() || character.getCurrentHealth() == character.getMaxHealth()) {
        std::cout << "No usable inventory available!" << std::endl << std::endl;
        return true;
    }

    //here the character does have items in inventory
    for (int i = 0; const auto& item : character.getInventory().getItems()) {
        cout << ++i << ". " << item->itemName << std::endl;
    }

    //get initial user input
    const int itemIndex = System::getSelection(1, character.getInventory().getItems().size());

    //call the function to use the potion and remove potion from vector
    character.getInventory().useItem(character, itemIndex - 1);

    return false;
}

//bfs function
std::vector<Point> PlayerManager::bfsSearch(const std::vector<std::vector<char> > &grid, Point a, const Point b, const int maxSteps) {
    const int r = grid.size();
    const int c = !grid.empty() ? grid[0].size() : 0;

    vector<vector<bool> > visited(r, vector<bool>(c, false));
    vector<vector<Point> > parent(r, vector<Point>(c, {-1, -1}));

    queue<pair<Point, int> > q;

    q.push({a, 0});
    visited[a.y][a.x] = true;

    //vectors to replicate movement a 4 directions
    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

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
            const int tempX = curr.x + dx[i];
            const int tempY = curr.y + dy[i];

            if (tempX < 0 || tempX >= c || tempY < 0 || tempY >= r)
                continue;

            if (grid[tempY][tempX] != '.')
                continue;

            if (visited[tempY][tempX])
                continue;

            visited[tempY][tempX] = true;
            parent[tempY][tempX] = curr;
            q.push({{tempX, tempY}, steps + 1});
        }
    }

    vector<Point> path;

    if (found) {
        for (Point temp = b; temp != Point{-1, -1}; temp = parent[temp.y][temp.x]) {
            path.push_back(temp);
        }

        reverse(path.begin(), path.end());
    }

    return path;
}

bool PlayerManager::validPoint(const int x, const int y, const Map &map) {
    if (x < map.getMapSize() && y < map.getMapSize() && x >= 0 && y >= 0) {
        if (map.getMap(players)[y][x] == '.') {
            return true;
        }
    }
    return false;
}

bool PlayerManager::isWin() const {
    return win;
}

const vector<Player> &PlayerManager::getPlayers() const {
    return players;
}

int PlayerManager::getTurns() const {
    return turn;
}

int PlayerManager::getCurrentPlayerID() const {
    if (turn % 2 == 1) {
        return 1;
    }
    return 2;
}

// bool PlayerManager::upDownMoves(const Character &c, const Point t) {
//     Point g = c.getCoords();
//     const int x0 = g.x;
//     const int y0 = g.y;
//
//     const int x1 = t.x;
//     const int y1 = t.y;
//
//     //check horizontal neighbors
//     if ((x0 == x1 - 1 || x0 == x1 + 1) && y0 == y1) {
//         return true;
//     }
//     //check vertical neighbors
//     if ((y0 == y1 - 1 || y0 == y1 + 1) && x0 == x1) {
//         return true;
//     }
//     return false;
// }

bool PlayerManager::validMove(Point location, const Point &increment, const vector<vector<char>> &map, const int steps) {
    for (int i = 0; i < steps; i++) {
        location += increment;
        if (location >= Point{0, 0} && location <= Point{7, 7}) {
            if (map[location.y][location.x] != '.') {
                return false;
            }
        }
        else {
            return false;
        }
    }
    return true;
}

// bool PlayerManager::transferItem(const Character &c, const Point t) {
//     Point g = c.getCoords();
//     const int x0 = g.x;
//     const int y0 = g.y;
//
//     const int x1 = t.x;
//     const int y1 = t.y;
//
//     //check horizontal neighbors
//     if ((x0 == x1 - 1 || x0 == x1 + 1) && y0 == y1) {
//         return true;
//     }
//     //check vertical neighbors
//     if ((y0 == y1 - 1 || y0 == y1 + 1) && x0 == x1) {
//         return true;
//     }
//     return false;
// }
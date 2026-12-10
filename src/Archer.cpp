//
// Created by leafy on 11/19/2026.
//

#include "Archer.h"
#include <iomanip>
#include <limits>

#include "Map.h"
#include "OutOfBoundsException.h"
#include "Player.h"

Archer::Archer(const int playerID) {
    type = "Archer";
    maxMovement = 3;
    maxHealth = 70;
    currentHealth = maxHealth;
    damage = 20;
    specialDamage = 35;
    range = 3;
    this->playerID = playerID;
    coords = playerID % 2 == 0 ? Point{1, 0} : Point{6, 7};
    inventory = Inventory("Archer");
}

void Archer::attack(const Map& map, const vector<Player> &players) {
    // Prints the directions
    // cout << endl << "   ^" << endl << "    W" << endl << "< A   D >" << endl << "    S" << endl << "    v" << endl;

    // bool flag{};
    // char direction{};
    // do {
    //     if (!cin || flag) {
    //         cin.clear();
    //         cin.ignore(numeric_limits<streamsize>::max(), '\n');
    //         cout << "Error: Invalid direction!" << endl;
    //     }

    //     cout << "Direction: ";
    //     cin >> direction;
    //     direction = static_cast<char>(toupper(direction));

    //     if (direction != 'W' && direction != 'A' && direction != 'S' && direction != 'D') {
    //         flag = true;
    //     }

    // } while (!cin || flag);
    char direction = getDirection(map);

    // W = {0, 1}, A = {-1, 0}, S = {0, -1}, D = {1, 0}
    Point increment = {direction == 'A' || direction == 'D' ? (direction == 'A' ? -1 : 1) : 0,
        direction == 'W' || direction == 'S' ? (direction == 'S' ? -1 : 1) : 0};

    Point arrow = coords;
    for (int i = 0; i < range; i++) {
        arrow += increment;
        // Check that coords are within bounds
        if (arrow >= Point{0, 0} && arrow <= Point{7, 7}) {
            if (map.getMap(players)[arrow.y][arrow.x] == '#') {
                cout << "Your arrow hit a wall!" << endl;
                break;
            }
            for (auto& player : players) {
                for (auto& character : player.getCharacters()) {
                    if (arrow == character->getCoords() && player.getId() != getPlayerId()) {
                        hurt(damage);
                    }
                }
            }
        }
        else {
            throw OutOfBoundsException("Arrow flew out of bounds!");
        }
    }
}

void Archer::specialAbility(const Map &map, vector<Player> &players) {
    // Prints the directions
    cout << endl << "   ^" << endl << "    W" << endl << "< A   D >" << endl << "    S" << endl << "    v" << endl;

    bool flag{};
    char direction{};
    do {
        if (!cin || flag) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Invalid direction!" << endl;
        }

        cout << "Direction: ";
        cin >> direction;
        direction = static_cast<char>(toupper(direction));

        if (direction != 'W' && direction != 'A' && direction != 'S' && direction != 'D') {
            flag = true;
        }

    } while (!cin || flag);

    // W = {0, 1}, A = {-1, 0}, S = {0, -1}, D = {1, 0}
    Point increment = {direction == 'A' || direction == 'D' ? (direction == 'A' ? -1 : 1) : 0,
        direction == 'W' || direction == 'S' ? (direction == 'S' ? -1 : 1) : 0};

    Point arrow = coords;
    for (int i = 0; i < range; i++) {
        arrow += increment;
        // Check that coords are within bounds
        if (arrow >= Point{0, 0} && arrow <= Point{7, 7}) {
            if (map.getMap(players)[arrow.y][arrow.x] == '#') {
                cout << "Your power shot hit a wall!" << endl;
                break;
            }
            for (auto& player : players) {
                for (auto& character : player.getCharacters()) {
                    if (arrow == character->getCoords() && player.getId() != getPlayerId()) {
                        hurt(damage);
                    }
                }
            }
        }
        else {
            throw OutOfBoundsException("Arrow flew out of bounds!");
        }
    }
}
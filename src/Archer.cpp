//
// Created by leafy on 11/19/2026.
//

#include "Archer.h"
#include <iomanip>
#include <limits>

#include "Map.h"
#include "OutOfBoundsException.h"
#include "Player.h"

Archer::Archer(const int playerID) : Character("Archer", 20, 3, 70, 3, playerID) {
    specialDamage = 35;
    coords = playerID % 2 == 0 ? Point{1, 0} : Point{6, 7};
    powerShotCooldown = 0;
    inventory = Inventory("Archer");
}

void Archer::attack(const Map& map, const vector<Player> &players) {
    const char direction = getDirection(map);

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
                if (player.getId() != playerID) {
                    for (auto& character : player.getCharacters()) {
                        if (arrow == character->getCoords()) {
                            hurt(damage);
                        }
                    }
                }
            }
        }
        else {
            throw OutOfBoundsException("Your arrow flew out of bounds!");
        }
    }
}

void Archer::specialAbility(const Map &map, vector<Player> &players) {
    const char direction = Character::getDirection(map);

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
            throw OutOfBoundsException("Your arrow flew out of bounds!");
        }
    }
}
//
// Created by leafy on 11/19/2026.
//

#include "Archer.h"
#include <iomanip>
#include <limits>

#include "Map.h"
#include "Exceptions.h"
#include "Player.h"

Archer::Archer(const int playerID) : Character("Archer", 20, 3, 70, 3, 1, playerID) {
    specialDamage = 35;
    coords = playerID % 2 == 1 ? Point{1, 0} : Point{6, 7};
    powerShotCooldown = 0;
    for (int i = 0; i < numPotions; i++) {
        inventory.itemsPush(make_unique<Potion>());
    }
}

void Archer::attack(const Map& map, vector<Player> &players) {
    const Point increment = getDirection();

    Point arrow = coords;
    for (int i = 0; i < range; i++) {
        arrow += increment;
        // Check that coords are within bounds
        try {
            if (arrow >= Point{0, 0} && arrow <= Point{7, 7}) {
                if (map.getMap(players)[arrow.y][arrow.x] == '#') {
                    cout << "Your arrow hit a wall!" << endl << endl;
                    return;
                }
                for (auto& player : players) {
                    if (player.getId() != playerID) {
                        for (auto& character : player.getCharacters()) {
                            if (arrow == character->getCoords()) {
                                character->hurt(damage, player);
                                return;
                            }
                        }
                    }
                }
            }
            else {
                throw OutOfBoundsException("Your arrow flew out of bounds!");
            }
        }
        catch (const OutOfBoundsException& e) {
            cout << "Error: " << e.what() << endl << endl;
            return;
        }
    }
    cout << "Your attack wasn't very effective!" << endl << endl;
}

bool Archer::specialAbility(const Map &map, vector<Player> &players) {
    if (powerShotCooldown) {
        cout << "Your ultimate is still on cooldown!" << endl << endl;
        return true;
    }

    powerShotCooldown = 3;

    const Point increment = getDirection();

    Point arrow = coords;
    for (int i = 0; i < range; i++) {
        arrow += increment;
        // Check that coords are within bounds
        try {
            if (arrow >= Point{0, 0} && arrow <= Point{7, 7}) {
                if (map.getMap(players)[arrow.y][arrow.x] == '#') {
                    cout << "Your power shot hit a wall!" << endl << endl;
                    return false;
                }
                for (auto& player : players) {
                    for (auto& character : player.getCharacters()) {
                        if (arrow == character->getCoords() && player.getId() != getPlayerId()) {
                            character->hurt(specialDamage, player);
                            return false;
                        }
                    }
                }
            }
            else {
                throw OutOfBoundsException("Your power shot flew out of bounds!");
            }
        }
        catch (const OutOfBoundsException& e) {
            cout << "Error: " << e.what() << endl << endl;
            return false;
        }
    }
    cout << "Your attack wasn't very effective!" << endl << endl;
    return false;
}

bool Archer::isArcher() const {
    return true;
}

bool Archer::isMage() const {
    return false;
}

bool Archer::isWarrior() const {
    return false;
}

void Archer::decrementCooldowns() {
    if (powerShotCooldown) {
        powerShotCooldown--;
    }
}
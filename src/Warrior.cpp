//
// Created by leafy on 11/19/2026.
//

#include "Warrior.h"
#include <iomanip>
#include <limits>

#include "OutOfBoundsException.h"
#include "Player.h"

Warrior::Warrior(const int playerID) : Character("Warrior", 25, 1, 100, 2, playerID) {
    coords = playerID % 2 == 0 ? Point{0, 0} : Point{5, 7};
    inventory = Inventory("Warrior");
    shieldDamageReduction = 0.5;
    shieldActiveFlag = false;
}

void Warrior::attack(const Map &map, const vector<Player> &players) {
    char direction = getDirection(map);

    // W = {0, 1}, A = {-1, 0}, S = {0, -1}, D = {1, 0}
    Point increment = {direction == 'A' || direction == 'D' ? (direction == 'A' ? -1 : 1) : 0,
        direction == 'W' || direction == 'S' ? (direction == 'S' ? -1 : 1) : 0};

    Point sword = coords;
    sword += increment;
    // Check that coords are within bounds
    if (sword >= Point{0, 0} && sword <= Point{7, 7}) {
        if (map.getMap(players)[sword.y][sword.x] == '#') {
            cout << "Your swing hit a wall!" << endl;
        }
        else {
            for (auto& player : players) {
                if (player.getId() != playerID) {
                    for (auto& character : player.getCharacters()) {
                        if (sword == character->getCoords()) {
                            hurt(damage);
                        }
                    }
                }
            }
        }
    }
    else {
        throw OutOfBoundsException("Your swing went out of bounds!");
    }
}

void Warrior::specialAbility(const Map &map, vector<Player> &players) {
    if (defenseFlag) {
        cout << "Shield ultimate cannot be combined with defend!" << endl;
        return;
    }
    shieldActiveFlag = true;
}

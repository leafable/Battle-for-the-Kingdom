//
// Created by leafy on 11/19/2026.
//

#include "Warrior.h"
#include <iomanip>
#include <limits>

#include "Exceptions.h"
#include "Player.h"

Warrior::Warrior(const int playerID) : Character("Warrior", 25, 1, 100, 2, 1, playerID) {
    coords = playerID % 2 == 1 ? Point{0, 0} : Point{5, 7};
    shieldMultiplier = 0.5;
    shieldFlag = false;
    for (int i = 0; i < numPotions; i++) {
        inventory.itemsPush(make_unique<Potion>());
    }
}

void Warrior::attack(const Map &map, vector<Player> &players) {
    const Point increment = getDirection();

    Point sword = coords;
    for (int i = 0; i < range; i++) {
        sword += increment;
        // Check that coords are within bounds
        try {
            if (sword >= Point{0, 0} && sword <= Point{7, 7}) {
                if (map.getMap(players)[sword.y][sword.x] == '#') {
                    cout << "Your swing hit a wall!" << endl << endl;
                    return;
                }
                for (auto& player : players) {
                    if (player.getId() != playerID) {
                        for (auto& character : player.getCharacters()) {
                            if (sword == character->getCoords()) {
                                character->hurt(damage, player);
                                return;
                            }
                        }
                    }
                }
            }
            else {
                throw OutOfBoundsException("Your swing went out of bounds!");
            }
        }
        catch (const OutOfBoundsException& e) {
            cout << "Error: " << e.what() << endl << endl;
            return;
        }
    }
    cout << "Your attack wasn't very effective!" << endl << endl;
}

bool Warrior::specialAbility(const Map &map, vector<Player> &players) {
    if (defenseFlag) {
        cout << "Shield ultimate cannot be combined with defend!" << endl << endl;
        return true;
    }
    if (shieldFlag) {
        cout << "Shield is already active!" << endl << endl;
        return true;
    }
    shieldFlag = true;
    return false;
}

void Warrior::hurt(int dmg, Player &player) {
    if (shieldFlag) {
        dmg *= shieldMultiplier;
        shieldFlag = false;
    }
    Character::hurt(dmg, player);
}

bool Warrior::isArcher() const {
    return false;
}

bool Warrior::isMage() const {
    return false;
}

bool Warrior::isWarrior() const {
    return true;
}

void Warrior::disableDefense() {
    Character::disableDefense();
    shieldFlag = false;
}

bool Warrior::getShieldFlag() const {
    return shieldFlag;
}

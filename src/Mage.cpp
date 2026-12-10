//
// Created by leafy on 11/19/2026.
//

#include "Mage.h"
#include <iomanip>
#include <limits>

#include "OutOfBoundsException.h"
#include "Player.h"

Mage::Mage(const int playerID) : Character("Mage", 30, 2, 60, 2, playerID) {
    coords = playerID % 2 == 0 ? Point{2, 0} : Point{7, 7};
    inventory = Inventory("Mage");
    healAmount = 20;
}

void Mage::attack(const Map& map, const vector<Player> &players) {
    const char direction = getDirection(map);

    // W = {0, 1}, A = {-1, 0}, S = {0, -1}, D = {1, 0}
    Point increment = {direction == 'A' || direction == 'D' ? (direction == 'A' ? -1 : 1) : 0,
        direction == 'W' || direction == 'S' ? (direction == 'S' ? -1 : 1) : 0};

    Point spell = coords;
    spell += increment;
    // Check that coords are within bounds
    if (spell >= Point{0, 0} && spell <= Point{7, 7}) {
        if (map.getMap(players)[spell.y][spell.x] == '#') {
            cout << "Your spell hit a wall!" << endl;
        }
        else {
            for (auto& player : players) {
                if (player.getId() != playerID) {
                    for (auto& character : player.getCharacters()) {
                        if (spell == character->getCoords()) {
                            hurt(damage);
                        }
                    }
                }
            }
        }
    }
    else {
        throw OutOfBoundsException("Your spell went out of bounds!");
    }
}

void Mage::specialAbility(const Map &map, vector<Player> &players) {
    cout << "Type Y if you want to heal yourself and O if you want to heal others" << endl;
    bool flag1{};
    char target{};

    do{
        if (!cin || flag1) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Invalid direction!" << endl;
        }

        cout << "Target: ";
        cin >> target;
        target = static_cast<char>(toupper(target));

        if (target != 'Y' && target != 'O') {
            flag1 = true;
        }
    } while(!cin || flag1);

    if (target == 'Y') {
        setCurrentHealth(currentHealth + healAmount);
        return;
    }

    for (int i = 0; const auto& character : players[getPlayerId() - 1].getCharacters()) {
        if (character->getCoords() >= Point{coords.x - 2, coords.y - 2} &&
            character->getCoords() <= Point{coords.x + 2, coords.y + 2}) {
            cout << ++i << ". " << character->getType() << endl;
        }
    }

    bool flag2{};
    int input;

    do {
        if (!cin || flag2) {
            flag2 = false;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Invalid selection!" << endl;
        }

        cout << "Select a character: ";
        cin >> input;

        if (input < 1 || input > players[getPlayerId() - 1].getCharacters().size()) {
            flag2 = true;
        }
    } while (flag2);

    players[playerID - 1].getCharacters()[input - 1]->setCurrentHealth(
        players[playerID - 1].getCharacters()[input - 1]->getCurrentHealth() + healAmount);
}
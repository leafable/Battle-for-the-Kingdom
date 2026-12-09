//
// Created by leafy on 11/19/2026.
//

#include "Warrior.h"
#include <iomanip>

#include "OutOfBoundsException.h"

Warrior::Warrior(const int playerID) {
    type = "Warrior";
    maxMovement = 3;
    maxHealth = 100;
    currentHealth = maxHealth;
    damage = 20;
    range = 3;
    this->playerID = playerID;
    coords = playerID % 2 == 0 ? Point{0, 0} : Point{5, 7};
    shieldDamageReduction = 0.5;
    shieldActiveFlag = false;
}

void Warrior::attack(const Map& map, const vector<Player> &players) {
    char direction = getDirection(map);

    // W = {0, 1}, A = {-1, 0}, S = {0, -1}, D = {1, 0}
    Point increment = {direction == 'A' || direction == 'D' ? (direction == 'A' ? -1 : 1) : 0,
        direction == 'W' || direction == 'S' ? (direction == 'S' ? -1 : 1) : 0};

    Point sword = coords;
    sword += increment;
    // Check that coords are within bounds
    if (sword >= Point{0, 0} && sword <= Point{7, 7}) {
        if (map.getMap(players)[sword.y][sword.x] == '#') {
            cout << "Your sword hit a wall!" << endl;
            break;
        }
        for (auto& player : players) {
            for (auto& character : player.getCharacters()) {
                if (sword == character->getCoords() && player.getId() != getPlayerId()) {
                    hurt(damage);
                }
            }
        }
    }
    else {
        throw OutOfBoundsException("Your sword went out of bounds!");
    }
}

void Warrior::shield(const Map &map, vector<Player> &players) {
    cout << "Type Y if you want to shield yourself and O if you want to shield others" << endl;
    do{
        bool flag{};
        char target{};
        if (!cin || flag) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Invalid direction!" << endl;
        }

        cout << "Target: ";
        cin >> target;
        target = static_cast<char>(toupper(target));

        if (target != 'Y' && target != 'O') {
            flag = true;
        }
    }while(!cin || flag);

    if(target == 'O'){
        char direction = getDirection(map);

        // W = {0, 1}, A = {-1, 0}, S = {0, -1}, D = {1, 0}
        Point increment = {direction == 'A' || direction == 'D' ? (direction == 'A' ? -1 : 1) : 0,
        direction == 'W' || direction == 'S' ? (direction == 'S' ? -1 : 1) : 0};
    }

    Point shield = coords;
    if(target == 'O'){
        shield += increment;
    }

    // Check that coords are within bounds
    if (shield >= Point{0, 0} && shield <= Point{7, 7}) {
        if (map.getMap(players)[shield.y][shield.x] == '#') {
            cout << "Your heal hit a wall!" << endl;
            break;
        }
        for (auto& player : players) {
            for (auto& character : player.getCharacters()) {
                if (shield == character->getCoords() && player.getId() == getPlayerId()) {
                    shieldActiveFlag = true;
                    setHealth(healAmount);
                }
            }
        }
    }
    else {
        throw OutOfBoundsException("Shield went out of bounds!");
    }
}

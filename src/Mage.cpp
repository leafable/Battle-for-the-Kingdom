//
// Created by leafy on 11/19/2026.
//

#include "Mage.h"
#include <iomanip>

#include "OutOfBoundsException.h"

Mage::Mage(const int playerID) {
    type = "Mage";
    maxMovement = 2;
    maxHealth = 60;
    currentHealth = maxHealth;
    damage = 30;
    range = 3;
    this->playerID = playerID;
    coords = playerID % 2 == 0 ? Point{2, 0} : Point{7, 7};
    inventory = Inventory("Mage");
    healAmount = 20;
}

void Mage::attack(const Map& map, const vector<Player> &players) {
    char direction = getDirection(map);

    // W = {0, 1}, A = {-1, 0}, S = {0, -1}, D = {1, 0}
    Point increment = {direction == 'A' || direction == 'D' ? (direction == 'A' ? -1 : 1) : 0,
        direction == 'W' || direction == 'S' ? (direction == 'S' ? -1 : 1) : 0};

    Point spell = coords;
    spell += increment;
    // Check that coords are within bounds
    if (spell >= Point{0, 0} && spell <= Point{7, 7}) {
        if (map.getMap(players)[spell.y][spell.x] == '#') {
            cout << "Your spell hit a wall!" << endl;
            break;
        }
        for (auto& player : players) {
            for (auto& character : player.getCharacters()) {
                if (spell == character->getCoords() && player.getId() != getPlayerId()) {
                    hurt(damage);
                }
            }
        }
    }
    else {
        throw OutOfBoundsException("Your spell flew out of bounds!");
    }
}

void Mage::specialAbility(const Map &map, vector<Player> &players) {
    cout << "Type Y if you want to heal yourself and O if you want to heal others" << endl;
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
    
    Point heal = coords;
    for (int i = 0; i < 2; i++) {
        if(target == 'O'){
            heal += increment;
        }
        // Check that coords are within bounds
        if (heal >= Point{0, 0} && heal <= Point{7, 7}) {
            if (map.getMap(players)[heal.y][heal.x] == '#') {
                cout << "Your heal hit a wall!" << endl;
                break;
            }
            for (auto& player : players) {
                for (auto& character : player.getCharacters()) {
                    if (heal == character->getCoords() && player.getId() == getPlayerId()) {
                        setHealth(healAmount);
                    }
                }
            }
        }
        else {
            throw OutOfBoundsException("heal flew out of bounds!");
        }
    }
}
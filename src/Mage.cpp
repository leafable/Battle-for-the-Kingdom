//
// Created by leafy on 11/19/2026.
//

#include "Mage.h"
#include <iomanip>
#include <limits>

#include "Exceptions.h"
#include "Player.h"
#include "System.h"

Mage::Mage(const int playerID) : Character("Mage", 30, 1, 60, 2, 0, playerID) {
    coords = playerID % 2 == 1 ? Point{2, 0} : Point{7, 7};
    healAmount = 20;
    healsLeft = 2;
    for (int i = 0; i < numPotions; i++) {
        inventory.itemsPush(make_unique<Potion>());
    }
}

void Mage::attack(const Map& map, vector<Player> &players) {
    const Point increment = getDirection();

    Point spell = coords;
    for (int i = 0; i < range; i++) {
        spell += increment;
        // Check that coords are within bounds
        try {
            if (spell >= Point{0, 0} && spell <= Point{7, 7}) {
                if (map.getMap(players)[spell.y][spell.x] == '#') {
                    cout << "Your spell hit a wall!" << endl << endl;
                    return;
                }
                for (auto& player : players) {
                    if (player.getId() != playerID) {
                        for (auto& character : player.getCharacters()) {
                            if (spell == character->getCoords()) {
                                character->hurt(damage, player);
                                return;
                            }
                        }
                    }
                }
            }
            else {
                throw OutOfBoundsException("Your spell went out of bounds!");
            }
        }
        catch (const OutOfBoundsException& e) {
            cout << "Error: " << e.what() << endl << endl;
            return;
        }
    }
    cout << "Your attack wasn't very effective!" << endl << endl;
}

bool Mage::specialAbility(const Map &map, vector<Player> &players) {
    if (!healsLeft) {
        cout << "You have no heals left!" << endl << endl;
        return true;
    }

    vector<Character*> charactersInRadius{};
    for (const auto& player : players) {
        if (player.getId() == playerID) {
            for (int i = 0; const auto& character : player.getCharacters()) {
                if (character->getCoords() >= Point{coords.x - 2, coords.y - 2} &&
                    character->getCoords() <= Point{coords.x + 2, coords.y + 2} &&
                    character->getCurrentHealth() != character->getMaxHealth()) {
                    charactersInRadius.push_back(character.get());
                    std::cout << (i + 1) << ". " << character->getType() << " (HP: " << character->getCurrentHealth() <<
                            "/" << character->getMaxHealth() << ")" << std::endl;
                    i++;
                    }
            }
            break;
        }
    }

    if (!charactersInRadius.empty()) {
        const int targetCharacter = System::getSelection(1, charactersInRadius.size());
        charactersInRadius[targetCharacter - 1]->setCurrentHealth(charactersInRadius[targetCharacter - 1]->getCurrentHealth() + healAmount);
        healsLeft--;
        return false;
    }
    cout << "No characters nearby!" << endl << endl;
    return true;
}

bool Mage::isArcher() const {
    return false;
}

bool Mage::isMage() const {
    return true;
}

bool Mage::isWarrior() const {
    return false;
}
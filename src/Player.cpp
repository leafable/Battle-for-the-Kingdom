//
// Created by admin on 11/30/26.
//

#include "Player.h"

#include <memory>

#include "Archer.h"
#include "Mage.h"
#include "Warrior.h"

Player::Player(int playerId) {
    id = playerId;
    turn = 0;

    c.push_back(make_unique<Warrior>(playerId));
    c.push_back(make_unique<Archer>(playerId));
    c.push_back(make_unique<Mage>(playerId));
}

int Player::getId() const {
    return id;
}

const vector<unique_ptr<Character>> &Player::getCharacters() const {
    return c;
}

void Player::eliminateCharacter(const Point &coords) {
    for (int index = 0; const auto& it : c) {
        if (it->getCoords() == coords) {
            c.erase(c.begin() + index);
            return;
        }
        index++;
    }
}
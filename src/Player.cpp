//
// Created by admin on 11/30/26.
//

#include "Player.h"

Player::Player(int playerId) {
    id = playerId;
    turn = 0;

}

int Player::getId() const {
    return id;
}

void Player::incrementTurn() {
    turn++;
}

std::vector<Character>& Player::getCharacters() {
    return c;
}

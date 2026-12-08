//
// Created by admin on 11/30/26.
//

#ifndef P3_PLAYER_H
#define P3_PLAYER_H
#include <memory>
#include <vector>
#include "Character.h"
#include "Inventory.h"

class Player {
    public:
    Player() = default;
    Player(int playerId);
    int getId() const;
    void incrementTurn();

    const std::vector<std::unique_ptr<Character>> &getCharacters() const;

    bool isAlive();



    private:
    int id;
    std::vector<std::unique_ptr<Character>> c;
    int turn;
    vector<Inventory> items;
    //bool lost;
};


#endif //P3_PLAYER_H

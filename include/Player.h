//
// Created by admin on 11/30/26.
//

#ifndef P3_PLAYER_H
#define P3_PLAYER_H
#include <vector>
#include "Character.h"


class Player {
    public:
    Player() = default;
    Player(int playerId);
    int getId() const;
    void incrementTurn();
    bool isAlive();
    std::vector<Character>& getCharacters();



    private:
    int id;
    std::vector<Character> c;
    int turn;
    //bool lost;
};


#endif //P3_PLAYER_H

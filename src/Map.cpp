//
// Created by leafy on 11/19/2026.
//

#include "Map.h"
#include <memory>
#include <sstream>
#include "Character.h"
#include "Player.h"

Map::Map(const vector<Point>& obstacles) {
    this->size = 8;
    map.assign(size, vector<char>(size, '.'));
    for (const auto& obstacle : obstacles) {
        map[obstacle.y][obstacle.x] = '#';
    }
}

vector<string> Map::getMapStr(const vector<Player> &players) const {
    stringstream ss;
    const vector<vector<char>> grid = getMap(players);
    vector<string> mapStr;
    mapStr.reserve(8);

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            ss << " " << grid[i][j] << " ";
        }
        ss << i;
        mapStr.push_back(ss.str());
        ss = {};
    }
    for (int i = 0; i < size; i++) {
        ss << " " << i << " ";
    }
    mapStr.push_back(ss.str());

    mapStr[0].append("  Player 1: W / A / M");
    mapStr[1].append("  Player 2: w / a / m");
    mapStr[3].append("          ^");
    mapStr[4].append("          W");
    mapStr[5].append("     < A     D >");
    mapStr[6].append("          S");
    mapStr[7].append("          v");

    return mapStr;
}

vector<vector<char>> Map::getMap(const vector<Player> &players) const {
    vector<vector<char>> grid = map;

    for (const auto& player : players) {
        for (const auto& character : player.getCharacters()) {
            grid[character->getCoords().y][character->getCoords().x] = character->getPlayerId() % 2 == 0 ? static_cast<char>(tolower(character->getType()[0])) : character->getType()[0];
        }
    }

    return grid;
}

int Map::getMapSize() const {
    return size;
}
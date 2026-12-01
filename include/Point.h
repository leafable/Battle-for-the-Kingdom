//
// Created by admin on 12/1/26.
//

#ifndef BATTLE_FOR_THE_KINGDOM_POINT_H
#define BATTLE_FOR_THE_KINGDOM_POINT_H

struct Point {
    int x, y;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }
};

#endif //BATTLE_FOR_THE_KINGDOM_POINT_H

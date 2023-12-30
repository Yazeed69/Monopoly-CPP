#ifndef FREETILE_H
#define FREETILE_H

#include "Tile.h"
#include "Player.h"


class FreeTile : Tile {
    public:
        FreeTile();
    private:
        int money;
};

#endif
#ifndef GOTILE_H
#define GOTILE_H

#include "Tile.h"

class GoTile : Tile {
    public:
        GoTile();
    private:
        int reward;
};

#endif
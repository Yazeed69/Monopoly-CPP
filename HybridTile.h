#ifndef HYBRIDTILE_H
#define HYBRIDTILE_H

#include "Tile.h"
#include "Player.h"

class HybridTile : Tile{
    public:
        HybridTile();
    private:
        Player* inJail;
};

#endif
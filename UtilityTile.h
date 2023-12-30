#ifndef UTILITYTILE_H
#define UTILITYTILE_H

#include "Tile.h"
#include "Player.h"

class UtilityTile : Tile { 
    public:
        UtilityTile();
    private:
        Player* owner;
        int price;
        int rent;
};

#endif
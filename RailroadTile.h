#ifndef RAILROADTILE_H
#define RAILROADTILE_H

#include "Tile.h"
#include "Player.h"

class RailroadTile : Tile {
    public:
        RailroadTile();
    private:
        Player* owner;
        int price;
        int rent;        
};

#endif
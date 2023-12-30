#ifndef PROPERTYTILE_H
#define PROPERTYTILE_H

#include "Tile.h"
#include "Player.h"

class PropertyTile : Tile{
    public:
        PropertyTile();
    private:
        std::string colorSet;
        Player* owner;
        int price;
        int* rent; 
        int houses;
        int mortgage;
        int houseCost;
        int hotelCost;
};

#endif
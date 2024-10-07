#ifndef PROPERTYTILE_H
#define PROPERTYTILE_H

#include "Tile.h"
#include "Player.h"

class PropertyTile : public Tile{
    public:
        PropertyTile(std::string color, std::string name, std::string abbreviation, std::string description, int purchase_price, int house_price, int* rent, int mortgage);
    private:
        Player* owner;
        int purchase_price;
        int house_price;
        int* rents; // 1house, 2h, 3h, 4h, hotel, 5 size array
        int mortgage;
};

#endif
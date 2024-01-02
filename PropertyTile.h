#ifndef PROPERTYTILE_H
#define PROPERTYTILE_H

#include "Tile.h"
#include "Player.h"

class PropertyTile : public Tile{
    public:
        PropertyTile();
        PropertyTile(std::string, std::string);
        void action() override{std::cout << getTileName() << std::endl;}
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
#ifndef PROPERTYTILE_H
#define PROPERTYTILE_H

#include "Tile.h"
#include "Player.h"

class PropertyTile : public Tile {
    public:
        PropertyTile();
        PropertyTile(std::string, std::string, std::string);
        std::string getDescription();
        void action() override;
        void desc() override;
    private:
        std::string colorSet;
        std::string description;
        Player* owner;
        int price;
        int* rent; 
        int houses;
        int mortgage;
        int houseCost;
        int hotelCost;
};

#endif
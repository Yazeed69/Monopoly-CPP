#ifndef RAILROADTILE_H
#define RAILROADTILE_H

#include "Tile.h"
#include "Player.h"

class RailroadTile : public Tile {
    public:
        RailroadTile();
        RailroadTile(std::string, std::string);
        void desc() override{
            std::cout << getTileAbbreviation() << std::endl;
            std::cout << "Control a vital piece of the transportation network to charge players for passage. Ownership of more railroads increases the rent." << std::endl;
        }
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        Player* owner;
        int price;
        int rent;
        int mortgage;        
};

#endif
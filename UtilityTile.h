#ifndef UTILITYTILE_H
#define UTILITYTILE_H

#include "Tile.h"
#include "Player.h"

class UtilityTile : public Tile { 
    public:
        UtilityTile();
        UtilityTile(std::string, std::string);
        void desc() override{
            std::cout << getTileAbbreviation() << std::endl;
            std::cout << "Acquire essential services like Water Works or Electric Company to charge opponents based on their dice roll." << std::endl;
        }
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        Player* owner;
        int price;
        int rent;
        int mortgage;
};

#endif
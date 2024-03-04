#ifndef CHESTTILE_H
#define CHESTTILE_H

#include "Tile.h"

class ChestTile : public Tile{
    public:
        ChestTile();
        ChestTile(std::string, std::string);
        void desc() override{
            std::cout << getTileAbbreviation() << std::endl;
            std::cout << "Draw a card from the Community Chest and discover unexpected fortunes or challenges that could change your game's fate." << std::endl;
        }
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        char type;
};

#endif
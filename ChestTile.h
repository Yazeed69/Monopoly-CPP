#ifndef CHESTTILE_H
#define CHESTTILE_H

#include "Tile.h"

class ChestTile : public Tile{
    public:
        ChestTile();
        ChestTile(std::string, std::string);
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        char type;
};

#endif
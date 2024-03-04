#ifndef GOTILE_H
#define GOTILE_H

#include "Tile.h"

class GoTile : public Tile {
    public:
        GoTile();
        GoTile(std::string, std::string);
        void desc() override{
            std::cout << getTileAbbreviation() << std::endl;
            std::cout << "The starting point that signifies new beginnings. Collect $200 each time you pass Go." << std::endl;
        }
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        int reward;
};

#endif
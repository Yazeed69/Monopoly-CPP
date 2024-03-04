#ifndef TOJAILTILE_H
#define TOJAILTILE_H

#include "Tile.h"

class ToJailTile : public Tile {
    public:
        ToJailTile();
        ToJailTile(std::string, std::string);
        void desc() override{
            std::cout << getTileAbbreviation() << std::endl;
            std::cout << "Direct route to jail - do not pass Go, do not collect $200. A setback that can change your strategic plans." << std::endl;
        }
        void action() override{std::cout << getTileName() << std::endl;}
    private:
};

#endif
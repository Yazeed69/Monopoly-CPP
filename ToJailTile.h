#ifndef TOJAILTILE_H
#define TOJAILTILE_H

#include "Tile.h"

class ToJailTile : public Tile {
    public:
        ToJailTile();
        ToJailTile(std::string, std::string);
        void action() override{std::cout << getTileName() << std::endl;}
    private:
};

#endif
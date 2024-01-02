#ifndef GOTILE_H
#define GOTILE_H

#include "Tile.h"

class GoTile : public Tile {
    public:
        GoTile();
        GoTile(std::string, std::string);
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        int reward;
};

#endif
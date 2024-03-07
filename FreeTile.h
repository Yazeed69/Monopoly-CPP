#ifndef FREETILE_H
#define FREETILE_H

#include "Tile.h"
#include "Player.h"


class FreeTile : public Tile {
    public:
        FreeTile();
        FreeTile(std::string, std::string);
        void action() override;
        void desc() override;
    private:
        int money;
};

#endif
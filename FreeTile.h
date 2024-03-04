#ifndef FREETILE_H
#define FREETILE_H

#include "Tile.h"
#include "Player.h"


class FreeTile : public Tile {
    public:
        FreeTile();
        FreeTile(std::string, std::string);
        void desc() override{
            std::cout << getTileAbbreviation() << std::endl;
            std::cout << "A safe haven where nothing happens, allowing players a brief respite from the competitive hustle." << std::endl;
        }
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        int money;
};

#endif
#ifndef TAXTILE_H
#define TAXTILE_H

#include "Tile.h"

class TaxTile : public Tile{
    public:
        TaxTile();
        TaxTile(std::string, std::string);
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        int tax;
};

#endif
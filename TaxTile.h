#ifndef TAXTILE_H
#define TAXTILE_H

#include "Tile.h"

class TaxTile : public Tile{
    public:
        TaxTile();
        TaxTile(std::string, std::string);
        void desc() override{
            std::cout << getTileAbbreviation() << std::endl;
            std::cout << "Pay your dues through income tax or luxury tax, a necessary evil that can deplete your funds." << std::endl;
        }
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        int tax;
};

#endif
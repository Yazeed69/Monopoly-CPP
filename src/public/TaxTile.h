#ifndef TAXTILE_H
#define TAXTILE_H

#include "Tile.h"

class TaxTile : public Tile {
    public:
        TaxTile(std::string color, std::string name, std::string abbreviation, std::string description, int tax_charge);
        int get_tax_charge();
        void Action (GameContext* context) override;
        void Clear() override;
    private:
        int tax_charge;
};


#endif
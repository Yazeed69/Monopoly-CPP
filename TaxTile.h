#ifndef TAXTILE_H
#define TAXTILE_H

#include "Tile.h"

class TaxTile : Tile{
    public:
        TaxTile();
    private:
        int tax;
};

#endif
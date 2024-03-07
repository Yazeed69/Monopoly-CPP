#ifndef HYBRIDTILE_H
#define HYBRIDTILE_H

#include "Tile.h"
#include "Player.h"

class HybridTile : public Tile{
    public:
        HybridTile();
        HybridTile(std::string, std::string);
        void action() override;
        void desc() override;
    private:
        Player* inJail;
};

#endif
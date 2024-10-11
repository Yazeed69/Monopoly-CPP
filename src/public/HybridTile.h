#ifndef HYBRIDTILE_H
#define HYBRIDTILE_H

#include "Tile.h"
#include "Player.h"

class HybridTile : public Tile {
    public:
        HybridTile(std::string color, std::string name, std::string abbreviation, std::string description);
        void Action (GameContext* context) override;
        void Clear() override;
    private:
};

#endif
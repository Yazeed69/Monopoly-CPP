#ifndef GOTILE_H
#define GOTILE_H

#include "Tile.h"

class GoTile : public Tile {
    public:
        GoTile(std::string color, std::string name, std::string abbreviation, std::string description);
        void Action (GameContext* context) override;
        void Clear() override;
    private:
};

#endif
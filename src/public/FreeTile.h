#ifndef FREETILE_H
#define FREETILE_H

#include "Tile.h"

class FreeTile : public Tile {
    public:
        FreeTile(std::string color, std::string name, std::string abbreviation, std::string description);
        void Action (GameContext* context) override;
        void Clear() override;
    private:
};

#endif
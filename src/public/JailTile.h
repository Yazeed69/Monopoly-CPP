#ifndef JAILTILE_H
#define JAILTILE_H

#include "Tile.h"

class JailTile : public Tile{
    public:
        JailTile(std::string color, std::string name, std::string abbreviation, std::string description);
        void Action (GameContext* context) override;
        void Clear() override;
    private:
};

#endif
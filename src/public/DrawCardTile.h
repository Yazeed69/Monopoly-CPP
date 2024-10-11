#ifndef DRAWCARDTILE_H
#define DRAWCARDTILE_H

#include "Tile.h"

class DrawCardTile : public Tile{
    public:
        DrawCardTile(std::string color, std::string name, std::string abbreviation, std::string description, char type);
        void Action (GameContext* context) override;
        void Clear() override;
    private:
        char type;
};

#endif
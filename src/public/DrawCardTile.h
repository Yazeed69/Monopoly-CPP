#ifndef DRAWCARDTILE_H
#define DRAWCARDTILE_H

#include "Tile.h"

class DrawCardTile : public Tile{
    public:
        DrawCardTile(std::string color, std::string name, std::string abbreviation, std::string description, char type);
    private:
        char type;
};

#endif
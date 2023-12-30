#ifndef TILE_H
#define TILE_H

#include <string>

class Tile{
    public:
        Tile();
        Tile(std::string, std::string);
        std::string getTileName();
        std::string getTileAbbreviation();
        void setTileName(std::string);
        void setTileAbbreviation(std::string);
    private:
    std::string name;
    std::string abbreviation;
};



#endif
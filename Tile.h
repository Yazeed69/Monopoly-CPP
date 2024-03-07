#ifndef TILE_H
#define TILE_H

#include "BoardMaster.h"
#include <string>
#include <iostream>
#include <sstream>
#include <cctype>

class Tile {
    public:
        Tile();
        Tile(std::string, std::string);

        std::string getTileName();
        std::string getTileAbbreviation();
        std::string getPath();
        std::string getDPath();
        void enterPath(char); // if a pawn enters a path, edit the path visually
        void exitPath(char); // if a pawn exits a path edit the path visually
        void setTileName(std::string);
        void setTileAbbreviation(std::string);
        void setPath(std::string);
        

        virtual void action() = 0;
        virtual void desc() = 0;
    private:
    std::string fixName(std::string); // takes a string, looks for upper letters then places spaces next to them, as they are all 1 string 
    bool isException(char);
    std::string name;
    std::string abbreviation;
    std::string path; // normal view path
    std::string dpath; // detailed path
};



#endif
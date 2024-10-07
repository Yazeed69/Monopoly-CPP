#ifndef TILE_H
#define TILE_H

#include <string>
#include "Colors.h"

class Tile{
    public:
        Tile(std::string color, std::string name, std::string abbreviation, std::string description);
        std::string get_color();
        std::string get_name();
        std::string get_description();
        std::string get_abbreviation();

        std::string get_path();
        std::string get_dpath();

        void enterPath(char pawn);
        void exitPath(char pawn);

        void cross();
        void land_on();
    private:
        std::string fixName(std::string);
        
        std::string color;
        std::string name;
        std::string abbreviation;
        std::string description;
        
        // board's path
        std::string path; 
        // board's debug path - shows ....
        std::string dpath;

        // metrics
        int landed_on;
        int crossed;
};

#endif
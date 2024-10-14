#ifndef TILE_H
#define TILE_H

#include <iostream>
#include <string>
#include "ConsoleMaster.h"
#include "Colors.h"

class GameContext;


class Tile{
    public:
        Tile(std::string color, std::string name, std::string abbreviation, std::string description);
        std::string get_color();
        std::string get_name();
        std::string get_description();
        virtual std::string get_abbreviation();
        void set_abbreviation(std::string abbreviation);

        std::string get_path();
        std::string get_dpath();
        std::string get_houses();

        void enterPath(char pawn);
        void exitPath(char pawn);

        void build_house();
        int get_num_of_houses();

        void cross();
        void land_on();

        virtual void Action(GameContext* context) = 0;
        virtual void Clear() = 0;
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

        std::string houses;
        int num_of_houses;

        // metrics
        int landed_on;
        int crossed;
};

#endif
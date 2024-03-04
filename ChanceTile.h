#ifndef CHANCETILE_H
#define CHANCETILE_H

#include "Tile.h"

class ChanceTile : public Tile{
    public:
        ChanceTile();
        ChanceTile(std::string, std::string);
        void desc() override{
            std::cout << getTileAbbreviation() << std::endl;
            std::cout << "Take a chance with a random event card - good or bad, it can alter the game's course in surprising ways." << std::endl;
        }
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        char type;
};

#endif
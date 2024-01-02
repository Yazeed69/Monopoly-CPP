#ifndef CHANCETILE_H
#define CHANCETILE_H

#include "Tile.h"

class ChanceTile : public Tile{
    public:
        ChanceTile();
        ChanceTile(std::string, std::string);
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        char type;
};

#endif
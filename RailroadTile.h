#ifndef RAILROADTILE_H
#define RAILROADTILE_H

#include "Tile.h"
#include "Player.h"

class RailroadTile : public Tile {
    public:
        RailroadTile();
        RailroadTile(std::string, std::string);
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        Player* owner;
        int price;
        int rent;
        int mortgage;        
};

#endif
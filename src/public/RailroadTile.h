#ifndef RAILROADTILE_H
#define RAILROADTILE_H

#include "Tile.h"
#include "Player.h"

class RailroadTile : public Tile {
    public:
        RailroadTile(std::string color, std::string name, std::string abbreviation, std::string description, int purchase_price, int mortgage);
        void Action (GameContext* context) override;
    private:
        Player* owner;
        int purchase_price;
        int rent; // determined by base price in game variables.
        int mortgage;
};

#endif 
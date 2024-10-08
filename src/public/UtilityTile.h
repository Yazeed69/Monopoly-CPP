#ifndef UTILITYTILE_H
#define UTILITYTILE_H

#include "Tile.h"
#include "Player.h"

class UtilityTile : public Tile{
    public:
        UtilityTile(std::string color, std::string name, std::string abbreviation, std::string description, int purchase_price, int mortgage);
        void Action (GameContext* context) override;
    private:
        Player* owner;
        int purchase_price;
        int mortgage;
};

#endif
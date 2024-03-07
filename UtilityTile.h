#ifndef UTILITYTILE_H
#define UTILITYTILE_H

#include "Tile.h"
#include "Player.h"

class UtilityTile : public Tile { 
    public:
        UtilityTile();
        UtilityTile(std::string, std::string);
        void action() override;
        void desc() override;
    private:
        Player* owner;
        int price;
        int rent;
        int mortgage;
};

#endif
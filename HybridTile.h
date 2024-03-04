#ifndef HYBRIDTILE_H
#define HYBRIDTILE_H

#include "Tile.h"
#include "Player.h"

class HybridTile : public Tile{
    public:
        HybridTile();
        HybridTile(std::string, std::string);
        void desc() override{
            std::cout << getTileAbbreviation() << std::endl;
            std::cout << "A dual-purpose tile that marks the thin line between freedom and confinement. Players either find themselves 'Just Visiting', watching from the sidelines, or 'In Jail', temporarily sidelined from the race for domination until they meet the conditions for release." << std::endl;
        }
        void action() override{std::cout << getTileName() << std::endl;}
    private:
        Player* inJail;
};

#endif
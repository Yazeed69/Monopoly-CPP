#ifndef DRAW_H
#define DRAW_H

#include "Tile.h"
#include <vector>
#include <functional>

class Draw : public Tile {
    public:
        Draw();
        Draw(const std::string& name, const std::string& abbreviation, const std::string& desc, bool type, const std::string& UI_color);

        Tile_State Action() override;
        Tile_State Action(Player* player) override;

    private:
        bool type; // 0 = chance, 1 = community chest
        std::vector<std::function<void()>> chance_cards;
        std::vector<std::function<void()>> community_chest_cards;
};

#endif
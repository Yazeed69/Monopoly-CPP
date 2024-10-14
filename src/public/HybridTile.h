#ifndef HYBRIDTILE_H
#define HYBRIDTILE_H

#include "Tile.h"
#include "Player.h"

class HybridTile : public Tile {
    public:
        HybridTile(std::string color, std::string name, std::string abbreviation, std::string description);
        std::string get_abbreviation() override;
        void send_to_jail(char pawn);
        void release(char pawn);
        void Action (GameContext* context) override;
        void Clear() override;
    private:
        std::string return_jail();
        std::string pawns_in_jail;
        int players_in_jail;
        const int max_players_in_jail = 4;
};

#endif
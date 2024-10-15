#ifndef BOARD_H
#define BOARD_H

#include <unordered_map>

#include "Tile.h"

class Player;

class Board {
    public:
        Board();

        Tile* get_tile(unsigned char i);

        void step_pawn(unsigned char i);
        void move_pawn();
        void remove_pawn();
        void place_pawn();

    private:
        Tile** tiles;
        std::unordered_map<Player*, int> players_locations;
};

#endif
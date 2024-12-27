#ifndef BOARD_H
#define BOARD_H

#include <unordered_map>
#include <fstream>


class Player;
class Tile;

class Board {
    public:
        Board();

        Tile* get_tile(unsigned char i) const;

        void place_pawn();
        void step_pawn(unsigned char i);
        void move_pawn();
        void remove_pawn();
        

    private:
        void create_tiles();
        Tile** tiles;
        std::unordered_map<Player*, int> players_locations;
};

#endif
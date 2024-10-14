#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include "Tiles.h"
#include "Dice.h"
#include "Player.h"
#include "BoardParameters.h"


class Board{
    public:
        Board(Player** players);
        void update_board();
        void print_board();
        int roll_dies();
        bool rolled_double();
        void clear_player(Player* player);
        HybridTile* get_jail_tile();
        // control pawns on board
        Tile* move_pawn(Player* player, int n, bool& reward);
        void step_pawn(Player* player);
        void remove_pawn(Player* player);
        void place_pawn(Player* player);
        std::unordered_map<Player*, int>& get_player_locations();
    private:
        void remove_player(Player* player);
        Dice* dies;
        Player** players;
        int players_size;
        Tile** tiles;
        std::string board;
        std::string debug_board;

        //init board functions
        bool valid;
        bool is_Within_Limits(char type, int count);
        bool is_File_Valid(std::string file_name);
        void place_players_on_board();
        std::unordered_map<Player*, int> player_locations;
};

#endif
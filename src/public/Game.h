#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Board.h"
#include <algorithm>

class Game{
    public:
        Game();
        void start_game();
        Player** get_players();
        Player* get_player();
        Board* get_board();
        void roll_dice();
        void end_turn();
    private:
        int turns;
        void init_players();
        void sort_players();
        bool duplicates();
        void sort();
        // game components
        Board* board;
        Player** players;
        Player* current_player;
};

#endif
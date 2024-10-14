#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Board.h"
#include "GameContext.h"
#include <algorithm>

class Game{
    public:
        Game(bool debug);
        Player** get_players();
        Player* get_player();
        Board* get_board();
        Tile* get_tile();
        void roll_dice();
        void move_player();
        void end_turn();
        GameContext* get_context();
        void reward_player(int reward, Player* player);
    private:
        int turns;
        void init_players(bool debug);
        void randomize_players_order();
        bool duplicates();
        void sort();
        // game components
        Board* board;
        Player** players;
        Player* current_player;
        Tile* current_tile;
        GameContext* context;
};

#endif
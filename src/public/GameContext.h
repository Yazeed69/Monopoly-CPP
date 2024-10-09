#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include "Player.h"
#include "Board.h"


class GameContext{
    public:
        GameContext(Board* board, Player** players);
        void update_context(Player* player);
        Board* get_board();
        Player* get_player();
        Player** get_players();
    private:
        Board* board;
        Player* current_player;
        Player** players;
};


#endif
#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include "Player.h"
#include "Board.h"
#include "ConsoleMaster.h"


class GameContext{
    public:
        GameContext(Board* board);
        void update_context(Player* player);
        Board* get_board();
        Player* get_player();
    private:
        Board* board;
        Player* current_player;
};


#endif
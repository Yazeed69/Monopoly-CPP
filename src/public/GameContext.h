#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include "Player.h"
#include "Board.h"
#include "Dice.h"

class GameContext {
    public:
        GameContext();
        
        Board* get_board() const;
        Player** get_players() const;
        Dice* get_die(unsigned char i);
        void roll_dice(Player* player);

    private:
        Board* board;
        Player** players;
        Dice** dies;
};

#endif
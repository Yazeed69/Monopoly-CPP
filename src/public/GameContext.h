#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include <vector>
#include <array>

#include "Board.h"
#include "Player.h"
#include "Dice.h"

class GameContext {
    public:
        GameContext();
        ~GameContext();

        std::vector<Player*> get_players() const;
        Board* get_board() const;
        Dice* get_die(unsigned char i) const;

        void roll_dice(Player* player);

    private:
        Board* board;
        std::vector<Player*> players;
        std::array<Dice*, 2> dies;
};

#endif
#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

class Player;
class Board;
class Dice;

class GameContext {
    public:
        GameContext();

        Player** get_players() const;
        Board* get_board() const;
        Dice* get_die(unsigned char i) const;

        void roll_dice(Player* player);

    private:
        Board* board;
        Player** players;
        Dice** dies;
};

#endif
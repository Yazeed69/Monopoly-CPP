#ifndef BOARDLOGIC_H
#define BOARDLOGIC_H

#include "Board.h"
#include "Player.h"


class BoardLogic{
    public:
        BoardLogic();
        void movePlayer(Board*, Player*, int);
    private:
        struct player_position {
            Player* player;
            int position;
        };
};

#endif
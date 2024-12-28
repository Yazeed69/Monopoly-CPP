#ifndef GAME_H
#define GAME_H

#include <random>
#include <chrono>

#include "GameContext.h"


class Game {
    public:
        Game();
        
        GameContext* get_context() const;

        void move_player();
        void end_turn();        

    private:
        GameContext* context;
};

#endif
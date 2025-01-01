#ifndef GAME_H
#define GAME_H

#include <random>
#include <chrono>

#include "GameContext.h"
#include "State.h"


class Game {
    public:
        Game();
        End_Turn_State handle_rent_payment(int rent);
        GameContext* get_context() const;
        void process_turn(State state, Game_State& game_state, unsigned char option);
        End_Turn_State process_turn(Tile_State state, unsigned char option);
        void end_turn();        

    private:
        GameContext* context;
};

#endif
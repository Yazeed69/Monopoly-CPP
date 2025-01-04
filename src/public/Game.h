#ifndef GAME_H
#define GAME_H

#include <random>
#include <chrono>

#include "GameContext.h"
#include "State.h"


class Game {
    public:
        Game();
        End_Turn_State handle_rent_payment(unsigned int rent);
        GameContext* get_context() const;

        void process_turn(State state, Game_State& game_state, unsigned int option, bool& valid_option);
        void process_manage_assets(Game_State& state, Manage_Assets_State& manage_asset_state, unsigned int option, std::vector<std::string>& full_sets, std::vector<std::string>& prices);
        const std::string game_process_card(Tile_State& tile_state);
        End_Turn_State process_turn(Tile_State state, unsigned int option);
        void end_turn();        

    private:
        GameContext* context;
};

#endif
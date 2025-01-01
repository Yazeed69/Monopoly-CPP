#ifndef UI_CONTROLLER_H
#define UI_CONTROLLER_H

#include <iostream>
#include <string>
#include <sstream>

#include "GameContext.h"
#include "State.h"


class UIController {
    public:
        UIController(GameContext* context);
        
        void clear_console();
        void print_board();

        const std::string& get_path(unsigned int i) const;
        const std::string& get_houses(unsigned int i) const;
        const std::string& get_abbreviation(unsigned int i) const;
        std::string get_player_name(unsigned int i) const;
        std::string get_player_assets(unsigned int i) const;
        std::string get_dice_roll(unsigned int i) const;

        void process_turn(State state);
        void process_turn(Tile_State state, Game_State& game_state);
        void process_turn(End_Turn_State state);
        
        void whose_turn();
        void prompt(std::string& message, std::vector<std::string>& options);
        void prompt(std::string message, std::vector<std::string> options);
        void reaction(std::string& message);
        void reaction(std::string message);


    private:
        GameContext* context;
        std::ostringstream board;
        std::ostringstream player_stream;
        std::ostringstream prompt_stream;
        std::ostringstream reaction_stream;
};

#endif
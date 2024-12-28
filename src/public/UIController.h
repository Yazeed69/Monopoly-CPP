#ifndef UI_CONTROLLER_H
#define UI_CONTROLLER_H

#include <iostream>
#include <string>
#include <sstream>

#include "GameContext.h"

class UIController {
    public:
        UIController(GameContext* context);
        
        void clear_console();
        void print_board();

        std::string get_path(unsigned char i);
        std::string get_houses(unsigned char i);
        std::string get_abbreviation(unsigned char i);
        std::string get_player_name(unsigned char i);
        std::string get_player_assets(unsigned char i);
        std::string get_dice_roll(unsigned char i);

        void prompt(std::string message, std::string options, unsigned char num_of_options);
        void reaction(std::string message);

    private:
        GameContext* context;
        std::ostringstream board;
        std::ostringstream prompt_stream;
        std::ostringstream reaction_stream;
};

#endif
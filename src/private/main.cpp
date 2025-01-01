#include "Game.h"
#include "UIController.h"
#include "State.h"


//GAME STATE
//TILE STATE

int main() {
    // Set up game and UI
    Game* game = new Game();
    UIController ui(game->get_context());
    Game_State game_state;
    End_Turn_State end_turn_state;
    unsigned int option;
    // Game Loop
    while (true){

        // initial roll
        ui.process_turn(State::NORMAL);
        std::cin >> option;
        game->process_turn(State::NORMAL, game_state, option);
        // landing on tile
        ui.process_turn(game->get_context()->get_current_tile()->Action(), game_state);
        std::cin >> option;
        end_turn_state = game->process_turn(game->get_context()->get_current_tile()->Action(), option);
        // ending turn
        ui.process_turn(end_turn_state);
        std::cin >> option;
        game->end_turn();
    }

    return 0;
}
#include "Game.h"
#include "UIController.h"
#include "State.h"


//GAME STATE
//TILE STATE

int main() {
    // Set up game and UI
    Game* game = new Game();
    UIController ui(game->get_context());

    State state;
    Game_State game_state;
    Tile_State tile_state;
    Tile_State temp_tile_state;
    End_Turn_State end_turn_state;
    Manage_Assets_State manage_assets_state;
    std::string card_text;
    unsigned int option;
    bool manage_assets = false;
    bool trade = false;
    bool valid_option = false;
    bool drew_card = false;

    // Game Loop
    while (true){

        state = (game->get_context()->get_current_player()->get_in_jail()) ? State::JAIL : State::NORMAL;
        if (state == State::JAIL){
            game->get_context()->set_current_tile(game->get_context()->get_tiles()[10]);
            if (game->get_context()->get_current_player()->get_rounds_in_jail() == 3){
                state = State::JAIL_LAST_ROUND;
            }
        }
        game_state = Game_State::NO_REWARD;
        tile_state = Tile_State::UNOWNED;
        temp_tile_state = Tile_State::UNOWNED;
        end_turn_state = End_Turn_State::CONTINUE;
        manage_assets = false;
        trade = false;
        valid_option = false;
        manage_assets_state = Manage_Assets_State::NULL_STATE;
        drew_card = false;

        // initial roll
        while (valid_option == false) {

            ui.process_turn(state, manage_assets, trade, valid_option);
            std::cin >> option;
            game->process_turn(state, game_state, option, valid_option);

            while (game_state == Game_State::MANAGE_ASSETS){
                std::vector<std::string> full_sets = game->get_context()->get_current_player()->get_bookkeeper()->full_sets();
                std::vector<std::string> prices;
                ui.process_manage_assets(game_state, full_sets, prices);
                std::cin >> option;
                game->process_manage_assets(game_state, manage_assets_state, option, full_sets, prices);
                ui.process_manage_assets(game_state, manage_assets_state, option, full_sets, prices);
            }
            if (game_state == Game_State::RESET_STATE){
                state = State::NORMAL;
                game_state = Game_State::NO_REWARD;
                tile_state = Tile_State::UNOWNED;
                end_turn_state = End_Turn_State::CONTINUE;
                manage_assets = false;
                trade = false;
                valid_option = false;
                manage_assets_state = Manage_Assets_State::NULL_STATE;
                game_state = Game_State::NO_REWARD;
                continue;
            } else if (game_state == Game_State::PAID_JAIL_FINE) {
                state = State::NORMAL;
                game_state = Game_State::NO_REWARD;
                tile_state = Tile_State::UNOWNED;
                end_turn_state = End_Turn_State::CONTINUE;
                manage_assets = false;
                trade = false;
                valid_option = false;
                manage_assets_state = Manage_Assets_State::NULL_STATE;
                game_state = Game_State::NO_REWARD;
                continue;
            } else {
                tile_state = game->get_context()->get_current_tile()->Action(game->get_context()->get_current_player());
                ui.process_turn(tile_state, game_state);
                if (tile_state == Tile_State::DRAW_CC || tile_state == Tile_State::DRAW_CHANCE){
                    drew_card = true;
                    card_text = game->game_process_card(tile_state);
                    ui.process_card(card_text);
                    if (game->get_context()->get_advanced()){
                        tile_state = game->get_context()->get_current_tile()->Action(game->get_context()->get_current_player());
                        ui.process_turn(tile_state, game_state);
                    }
                }
                std::cin >> option;
                end_turn_state = game->process_turn(tile_state, option);
                // ending turn
                ui.process_turn(end_turn_state);
                std::cin >> option;
            }
        }
        game->end_turn();
    }


    

    return 0;
}
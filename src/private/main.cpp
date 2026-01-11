#include "Game.h"
#include "UIController.h"
#include "State.h"
#include "Property.h"
#include "Player.h"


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
            if (game_state == Game_State::TRADE) {
                std::vector<Player*> active_players = game->get_context()->get_active_players();
                std::vector<Player*> candidates;
                std::vector<std::string> candidate_names;
                for (Player* player : active_players) {
                    if (player != game->get_context()->get_current_player()) {
                        candidates.push_back(player);
                        candidate_names.push_back(player->get_name());
                    }
                }
                if (candidates.empty()) {
                    ui.reaction("No available players to trade with.");
                } else {
                    candidate_names.push_back("Cancel");
                    ui.prompt("Choose a player to trade with:", candidate_names);
                    std::cin >> option;
                    if (option > 0 && option <= candidate_names.size() && option != candidate_names.size()) {
                        Player* trade_partner = candidates[option - 1];
                        std::vector<Tile*> assets = game->get_context()->get_current_player()->get_assets();
                        std::vector<Property*> properties;
                        std::vector<std::string> property_names;
                        for (Tile* asset : assets) {
                            Property* property = dynamic_cast<Property*>(asset);
                            if (property) {
                                properties.push_back(property);
                                property_names.push_back(property->get_name());
                            }
                        }
                        if (properties.empty()) {
                            ui.reaction("You have no properties to trade.");
                        } else {
                            property_names.push_back("Cancel");
                            ui.prompt("Select a property to trade:", property_names);
                            std::cin >> option;
                            if (option > 0 && option <= property_names.size() && option != property_names.size()) {
                                Property* selected_property = properties[option - 1];
                                ui.reaction("Enter the cash price for the trade (0 to cancel).");
                                unsigned int price = 0;
                                std::cin >> price;
                                if (price > 0) {
                                    ui.prompt(trade_partner->get_name() + ", do you accept this trade?", {"Yes", "No"});
                                    unsigned int accept_option = 0;
                                    std::cin >> accept_option;
                                    if (accept_option == 1) {
                                        if (!game->get_context()->transfer_property(game->get_context()->get_current_player(), trade_partner, selected_property, price)) {
                                            ui.reaction("Trade failed. The other player may not have enough funds.");
                                        } else {
                                            ui.reaction("Trade completed successfully.");
                                        }
                                    } else {
                                        ui.reaction("Trade declined.");
                                    }
                                }
                            }
                        }
                    }
                }
                game_state = Game_State::RESET_STATE;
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
        if (Player::get_active_players() <= 1) {
            ui.print_board();
            std::vector<Player*> active_players = game->get_context()->get_active_players();
            if (!active_players.empty()) {
                ui.reaction("Game over! Winner: " + active_players.front()->get_name());
            } else {
                ui.reaction("Game over! No remaining players.");
            }
            break;
        }
    }


    

    return 0;
}

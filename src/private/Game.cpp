#include "Game.h"

#include <algorithm>

Game::Game() {
    this->context = new GameContext();
}

GameContext* Game::get_context() const {
    return context;
}

void Game::process_turn(State state, Game_State& game_state, unsigned int option, bool& valid_option) {
    std::vector<std::string> full_sets;
    switch (state) {
        case State::NORMAL:
            switch (option) {
                case 1:
                    context->roll_dice(context->get_current_player());
                    context->set_current_tile(context->move_player(context->get_current_player()->get_roll(), game_state));
                    if (game_state == Game_State::PASSED_GO_REWARD || game_state == Game_State::LANDED_ON_GO_REWARD) {
                        context->get_current_player()->add_balance(200);
                    }
                    valid_option = true;
                    break;
                case 2:
                    game_state = Game_State::MANAGE_ASSETS;
                    break;
                case 3:
                    game_state = Game_State::TRADE;
                    break;
            }
            break;
        case State::JAIL:
            context->get_current_player()->increment_rounds_in_jail();
            switch (option) {
                case 1:
                    context->roll_dice(context->get_current_player());
                    if (context->get_current_player()->get_rolled_double()){
                        context->release_from_jail();
                        context->set_current_tile(context->move_player(context->get_current_player()->get_roll(), game_state));
                        if (game_state == Game_State::PASSED_GO_REWARD || game_state == Game_State::LANDED_ON_GO_REWARD) {
                            context->get_current_player()->add_balance(200);
                        }
                        state = State::NORMAL;
                    }
                    valid_option = true;
                    break;
                case 2:
                    if (context->get_current_player()->withdraw_balance(50)) {
                        context->release_from_jail();
                        state = State::NORMAL;
                        game_state = Game_State::PAID_JAIL_FINE;
                        valid_option = true;
                    } else {
                        context->declare_bankrupt(context->get_current_player(), nullptr);
                        valid_option = true;
                    }
                    break;
                case 3:
                    if (context->get_current_player()->use_get_out_of_jail_free_card()) {
                        context->release_from_jail();
                        state = State::NORMAL;
                        game_state = Game_State::PAID_JAIL_FINE;
                        valid_option = true;
                    }
                    break;
            }
            break;
        case State::JAIL_LAST_ROUND:
            switch (option) {
                case 1:
                    if (context->get_current_player()->withdraw_balance(50)){
                        context->release_from_jail();
                        state = State::NORMAL;
                        game_state = Game_State::PAID_JAIL_FINE;
                    } else {
                        context->declare_bankrupt(context->get_current_player(), nullptr);
                    }
                    valid_option = true;
                    break;
                case 2:
                    if (context->get_current_player()->use_get_out_of_jail_free_card()) {
                        context->release_from_jail();
                        game_state = Game_State::PAID_JAIL_FINE;
                        valid_option = true;
                    }
                    break;
            }
            break;
    }
}

void Game::process_manage_assets(Game_State& state, Manage_Assets_State& manage_asset_state, unsigned int option, std::vector<std::string>& full_sets, std::vector<std::string>& prices) {
    if (full_sets.size() == 0){
        manage_asset_state = Manage_Assets_State::NULL_STATE;
        state = Game_State::NO_REWARD;
        return;
    }
    if (option > full_sets.size()){
        manage_asset_state = Manage_Assets_State::NULL_STATE;
        state = Game_State::NO_REWARD;
        return;
    }
    full_sets[option - 1];
    if (context->get_current_player()->get_balance() >= std::stoi(prices[option - 1])){
        for (int i = 0; i < 40; i++){
            if (context->get_tiles()[i]->get_name() == full_sets[option - 1]){
                if (dynamic_cast<Street*>(context->get_tiles()[i])->get_num_houses() == 5){
                    manage_asset_state = Manage_Assets_State::BUILD_FAIL_MAX_BUILDINGS;
                    break;
                }
                Street* selected_street = dynamic_cast<Street*>(context->get_tiles()[i]);
                std::string color_set = selected_street->get_color_set();
                std::vector<Street*> set_streets = context->get_board()->get_color_set_assets(color_set);
                unsigned int min_houses = selected_street->get_num_houses();
                for (Street* street : set_streets) {
                    min_houses = std::min(min_houses, street->get_num_houses());
                }
                if (selected_street->get_num_houses() != min_houses) {
                    manage_asset_state = Manage_Assets_State::BUILD_FAIL_NOT_EQUAL_BUILDINGS;
                    break;
                }
                selected_street->build();
                context->get_current_player()->withdraw_balance(std::stoi(prices[option - 1]));
                manage_asset_state = Manage_Assets_State::BUILD_SUCCESS;
                break;
            }
        }
    } else {
        manage_asset_state = Manage_Assets_State::BUILD_FAIL_NO_MONEY;
    }
}

const std::string Game::game_process_card(Tile_State& tile_state) {
    std::string card_text;
    if (tile_state == Tile_State::DRAW_CC) {
        card_text = context->draw_community_chest();
    } else if (tile_state == Tile_State::DRAW_CHANCE) {
        card_text = context->draw_chance();
    }
    return card_text;
}

End_Turn_State Game::handle_rent_payment(unsigned int rent) {
    Tile* tile = context->get_current_tile();
    Player* owner = dynamic_cast<Property*>(tile)->get_owner();

    if (context->get_current_player()->withdraw_balance(rent)) {
        context->get_current_player()->set_last_paid_rent(rent);
        owner->add_balance(rent);
        return End_Turn_State::PAYED_RENT;
    } else {
        context->declare_bankrupt(context->get_current_player(), owner);
        return End_Turn_State::BANKRUPT;
    }
}


End_Turn_State Game::process_turn(Tile_State state, unsigned int option) {
    Tile* tile = context->get_current_tile();  // Retrieve current tile once
    Player* current_player = context->get_current_player();

    switch (state) {
        case Tile_State::UNOWNED:
            if (option == 1) {
                context->buy_property();
                return End_Turn_State::BOUGHT_PROPERTY;
            } else if (option == 2) {
                return End_Turn_State::PASSED_ON_PROPERTY;
            }
            break;

        case Tile_State::OWN_PROPERTY:
            return End_Turn_State::CONTINUE;

        case Tile_State::OWNED_STREET: {
            Street* street_tile = dynamic_cast<Street*>(tile);
            if (!street_tile) return End_Turn_State::CONTINUE;
            return handle_rent_payment(street_tile->get_rent());
        }

        case Tile_State::OWNED_RAILROAD: {
            Railroad* railroad_tile = dynamic_cast<Railroad*>(tile);
            if (!railroad_tile) return End_Turn_State::CONTINUE;
            unsigned int rent = railroad_tile->get_rent(railroad_tile->get_owner()->get_num_railroads());
            return handle_rent_payment(rent);
        }

        case Tile_State::OWNED_UTILITY: {
            Utility* utility_tile = dynamic_cast<Utility*>(tile);
            
            if (!utility_tile) return End_Turn_State::CONTINUE;
            unsigned int rent = utility_tile->get_rent(utility_tile->get_owner()->get_num_utilities(), context->get_current_player()->get_roll());
            return handle_rent_payment(rent);
        }

        case Tile_State::MORTGAGED:
        case Tile_State::DRAW_CC:
        case Tile_State::DRAW_CHANCE:
        case Tile_State::FREE:
            return End_Turn_State::CONTINUE;

        case Tile_State::TAX: {
            Tax* tax_tile = dynamic_cast<Tax*>(tile);
            if (!tax_tile) return End_Turn_State::CONTINUE;
            int tax = tax_tile->get_tax();
            if (current_player->withdraw_balance(tax)) {
                current_player->set_last_tax_paid(tax);
                return End_Turn_State::PAYED_TAX;
            } else {
                context->declare_bankrupt(current_player, nullptr);
                return End_Turn_State::BANKRUPT;
            }
        }

        case Tile_State::FREE_POT: {
            FreeParking* parking_tile = dynamic_cast<FreeParking*>(tile);
            if (!parking_tile) return End_Turn_State::CONTINUE;
            int pot = parking_tile->get_pot();
            if (pot > 0) {
                current_player->add_balance(pot);
                return End_Turn_State::FREE_POT;
            } else {
                return End_Turn_State::CONTINUE;
            }
        }

        case Tile_State::TO_JAIL:
            context->get_current_tile()->exit_path(current_player->get_pawn());
            context->get_players_locations()[current_player] = 10;
            current_player->set_in_jail(true);
            dynamic_cast<Hybrid*> (context->get_tiles()[10])->send_to_jail(current_player->get_pawn());
            context->set_current_tile(context->get_tiles()[10]);
            return End_Turn_State::TO_JAIL;

        default:
            return End_Turn_State::CONTINUE;
    }

    return End_Turn_State::CONTINUE;  // Default fallback
}



void Game::end_turn(){
    context->next_player();
}

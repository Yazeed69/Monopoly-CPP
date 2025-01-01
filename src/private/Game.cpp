#include "Game.h"

Game::Game() {
    this->context = new GameContext();
}

GameContext* Game::get_context() const {
    return context;
}

void Game::process_turn(State state, Game_State& game_state, unsigned char option) {
    switch (state) {
        case State::NORMAL:
            switch (option) {
                case 1:
                    context->roll_dice(context->get_current_player());
                    context->set_current_tile(context->move_player(context->get_current_player()->get_roll(), game_state));
                    if (game_state == Game_State::PASSED_GO_REWARD || game_state == Game_State::LANDED_ON_GO_REWARD) {
                        context->get_current_player()->add_balance(200);
                    }
                    break;
                case 2:
                    break;
                case 3:
                    break;
            }
            break;
        case State::JAIL:
            switch (option) {
                case 1:
                    context->roll_dice(context->get_current_player());
                    if (context->get_current_player()->get_rolled_double()){
                        context->release_from_jail();

                    }
                    break;
                case 2:
                    context->get_current_player()->withdraw_balance(50);
                    context->release_from_jail();
                    context->set_current_tile(context->move_player(context->get_current_player()->get_roll(), game_state));
                    if (game_state == Game_State::PASSED_GO_REWARD || game_state == Game_State::LANDED_ON_GO_REWARD) {
                        context->get_current_player()->add_balance(200);
                    }
                    break;
                case 3:
                    // use get out of jail free card
                    context->release_from_jail();
                    break;
            }
            break;
    }
}


End_Turn_State Game::handle_rent_payment(int rent) {
    Tile* tile = context->get_current_tile();
    Player* owner = dynamic_cast<Property*>(tile)->get_owner();

    if (context->get_current_player()->withdraw_balance(rent)) {
        context->get_current_player()->set_last_paid_rent(rent);
        owner->add_balance(rent);
        return End_Turn_State::PAYED_RENT;
    } else {
        return End_Turn_State::BANKRUPT;
    }
}


End_Turn_State Game::process_turn(Tile_State state, unsigned char option) {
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
            return handle_rent_payment(railroad_tile->get_rent(1));
        }

        case Tile_State::OWNED_UTILITY: {
            Utility* utility_tile = dynamic_cast<Utility*>(tile);
            if (!utility_tile) return End_Turn_State::CONTINUE;
            int rent = utility_tile->get_rent(1, current_player->get_roll());
            return handle_rent_payment(rent);
        }

        case Tile_State::MORTGAGED:
        case Tile_State::DRAW:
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
            current_player->set_in_jail(true);
            return End_Turn_State::TO_JAIL;

        default:
            return End_Turn_State::CONTINUE;
    }

    return End_Turn_State::CONTINUE;  // Default fallback
}



void Game::end_turn(){
    context->next_player();
}

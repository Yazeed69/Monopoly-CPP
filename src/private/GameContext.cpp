#include "GameContext.h"

GameContext::GameContext() {
    board = new Board();
    players = std::vector<Player*>(4);
    for (int i = 0; i < 4; i++) {
        players[i] = new Player("Player " + std::to_string(i + 1), 'A' + i, 1500);
        players_locations[players[i]] = 0;
        board->place_pawn(0, 'A' + i);
    }
    dies = {new Dice(), new Dice()};
    dies[0]->roll();
    dies[1]->roll();
    current_player = players[0];
}

GameContext::~GameContext(){
    delete board;
    for (int i = 0; i < 4; i++) {
        delete players[i];
    }
    delete dies[0];
    delete dies[1];
}

std::vector<Player*> GameContext::get_players() const {
    return players;
}

Player* GameContext::get_current_player() const {
    return current_player;
}

void GameContext::set_current_tile(Tile* tile) {
    current_tile = tile; 
}

std::unordered_map<Player *, int> GameContext::get_players_locations() const {
    return players_locations;
}

Tile *GameContext::get_current_tile() const {
    return current_tile;
}

Tile** GameContext::get_tiles() const {
    return board->get_tiles();
}

Board* GameContext::get_board() const {
    return board;
}

Dice* GameContext::get_die(unsigned int i) const {
    return dies[i];
}

Tile *GameContext::move_player(unsigned int roll, Game_State& reward) {
    auto it = players_locations.find(current_player);
    if (it != players_locations.end()){
        unsigned int initial_position = it->second%40;
        get_tiles()[initial_position]->exit_path(it->first->get_pawn());
        it->second += roll;
        unsigned int final_position = it->second%40;
        get_tiles()[final_position]->enter_path(it->first->get_pawn());
        if (initial_position + roll >= 40) {
            if ((initial_position + roll)%40 == 0){
                reward = Game_State::LANDED_ON_GO_REWARD;
            } else {
                reward = Game_State::PASSED_GO_REWARD;
            }
        } else {
            reward = Game_State::NO_REWARD;
        }
        return get_tiles()[final_position];
    }
}

void GameContext::roll_dice(Player *player) {
    dies[0]->roll();
    dies[1]->roll();
    player->set_roll(dies[0]->get_rolled() + dies[1]->get_rolled());
}

void GameContext::buy_property() {
    Property* property = dynamic_cast<Property*>(current_tile);
    if (property->get_owner() == nullptr) {
        if (current_player->get_balance() >= property->get_purchase_price()) {
            bool full_set = false;
            current_player->add_asset(property, full_set);
            if (full_set) {
                for (int i = 0; i < get_board()->get_color_set_assets(property->get_color_set()).size(); i++){
                    get_board()->get_color_set_assets(property->get_color_set())[i]->set_rent(dynamic_cast<Street*>(property)->get_full_set_rent());
                }
            }
            property->set_owner(current_player);
            current_player->withdraw_balance(property->get_purchase_price());
        }
    }
}

void GameContext::take_to_jail() {
    current_player->set_in_jail(true);
    dynamic_cast<Hybrid*>(get_tiles()[10])->send_to_jail(current_player->get_pawn());
    players_locations[current_player] = 10;
}

void GameContext::release_from_jail() {
    current_player->set_in_jail(false);
    dynamic_cast<Hybrid*>(get_tiles()[10])->release_from_jail(current_player->get_pawn());
}

unsigned int GameContext::get_turn() {
    return turn;
}

void GameContext::next_player() {
    turn = (++turn) % 4; 
    current_player = players[turn];
}

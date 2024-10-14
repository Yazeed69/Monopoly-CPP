#include "GameContext.h"


GameContext::GameContext(Board* board, Player** players){
    this->current_player = nullptr;
    this->board = board;
    this->players = players;
}

void GameContext::update_context(Player* new_player){
    this->current_player = new_player;
}

void GameContext::ref_jail_tile(HybridTile *jail){
    this->jail = jail;
}

void GameContext::send_to_jail(){
    get_player()->set_in_jail(true);
    get_board()->remove_pawn(get_player());
    get_board()->get_player_locations()[get_player()] = 10;
}

void GameContext::relesae_from_jail(){
    get_player()->set_in_jail(false);
    get_jail()->release(get_player()->get_pawn());
    get_board()->place_pawn(get_player());
}

HybridTile *GameContext::get_jail(){
    return jail;
}

Board* GameContext::get_board(){
    return board;
}

Player* GameContext::get_player(){
    return current_player;
}

Player** GameContext::get_players(){
    return players;
}
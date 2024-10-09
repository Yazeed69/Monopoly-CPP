#include "GameContext.h"


GameContext::GameContext(Board* board, Player** players){
    this->current_player = nullptr;
    this->board = board;
    this->players = players;
}

void GameContext::update_context(Player* new_player){
    this->current_player = new_player;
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
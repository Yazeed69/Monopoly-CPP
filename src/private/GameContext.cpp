#include "GameContext.h"


GameContext::GameContext(Board* board){
    this->current_player = nullptr;
    this->board = board;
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

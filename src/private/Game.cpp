#include "Game.h"


Game::Game() {
    this->context = new GameContext();
}

GameContext* Game::get_context() const {
    return context;
}

void Game::move_player() {

}

void Game::end_turn(){
    
}

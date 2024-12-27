#include "Game.h"
#include "GameContext.h"
#include "Player.h"
#include "Dice.h"
#include "Tile.h"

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

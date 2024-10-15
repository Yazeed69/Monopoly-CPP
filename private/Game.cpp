#include "Game.h"
#include "GameContext.h"


Game::Game() {
    this->context = new GameContext();
}

GameContext* Game::get_context() const {
    return context;
}

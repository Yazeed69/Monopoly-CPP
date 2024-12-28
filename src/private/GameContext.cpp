#include "GameContext.h"

GameContext::GameContext() {
    board = new Board();
    players = std::vector<Player*>(4);
    for (int i = 0; i < 4; i++) {
        players[i] = new Player();
    }
    dies = {new Dice(), new Dice()};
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

Board* GameContext::get_board() const {
    return board;
}

Dice* GameContext::get_die(unsigned char i) const {
    return dies[i];
}

void GameContext::roll_dice(Player *player) {
    dies[0]->roll();
    dies[1]->roll();
    player->set_roll(dies[0]->get_rolled() + dies[1]->get_rolled());
}
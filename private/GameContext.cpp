#include "GameContext.h"


GameContext::GameContext() {
    players = new Player*[4];
    board = new Board();
    dies = new Dice*[2];
}

Board* GameContext::get_board() const {
    return board;
}

Dice* GameContext::get_die(unsigned char i) {
    return dies[i];
}

void GameContext::roll_dice(Player *player) {
    dies[0]->roll();
    dies[1]->roll();
    player->set_roll(dies[0]->get_rolled() + dies[1]->get_rolled());
}

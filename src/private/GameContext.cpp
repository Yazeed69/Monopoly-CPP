#include "GameContext.h"

#include "Player.h"
#include "Board.h"
#include "Dice.h"


GameContext::GameContext() {
    board = new Board();
    players = new Player*[4];
    dies = new Dice*[2];
}

Player **GameContext::get_players() const {
    return nullptr;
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

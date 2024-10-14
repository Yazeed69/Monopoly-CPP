#include "Game.h"

// Default Game
Game::Game(bool debug = 0){
    turns = 0;
    init_players(debug);
    this->board = new Board(players);
    randomize_players_order();
    current_player = players[turns];
    this->context = new GameContext(this->board, this->players);
    this->context->update_context(current_player);
    this->context->ref_jail_tile(this->board->get_jail_tile());
}

Player** Game::get_players(){
    return players;
}

Player* Game::get_player(){
    return current_player;
}

Board* Game::get_board(){
    return board;
}

Tile* Game::get_tile(){
    return current_tile;
}

GameContext* Game::get_context(){
    return context;
}

void Game::reward_player(int reward, Player *player){
    player->set_balance(player->get_balance() + reward);
}

// roll dice, assign player the roll # they got, move the player pawn.
void Game::roll_dice(){
    int r = board->roll_dies();
    current_player->set_roll(r);
}

void Game::move_player(){
    bool reward;
    current_tile = board->move_pawn(current_player, current_player->get_roll(), reward);
    if (reward){
        reward_player(200, context->get_player());
    }
}

void Game::end_turn(){
    current_player = players[++turns%4];
    context->update_context(current_player);
}

bool Game::duplicates(){
    for (int i = 0; i < 4; i++){
        for (int j = i + 1; j < 4; j++){
            if (players[i]->get_roll() == players[j]->get_roll()){
                return true;
            }
        }
    }
    return false;
}

void Game::randomize_players_order(){
    bool sorted = false;
    while (!sorted){
        while (turns < 4){
            current_player = players[turns++];
            int r = board->roll_dies();
            current_player->set_roll(r);
        }
        std::sort(players, players + 4, Player::comparePlayersByRoll);
        if (duplicates()){
            sorted = false;
        } else {
            sorted = true;
        }
        turns = 0;
    }
    std::sort(players, players + 4, Player::comparePlayersByRoll);
    turns = 0;
    for (int i = 0; i < 4; i++){
        players[i]->set_roll(0);
    }
}


void Game::init_players(bool debug = false){
    this->players = new Player*[4];
    if (!debug){
        for (int i = 0; i < 4; i++){
            std::string name;
            char pawn;
            std::cout << "Enter Player" << i+1 << " name: ";
            std::cin >> name;
            std::cout << "Enter Player" << i+1 << " pawn: ";
            std::cin >> pawn;
            this->players[i] = new Player(name, pawn);
        }
    } else {
        this->players[0] = new Player("Player 1", 'A');
        this->players[1] = new Player("Player 2", 'B');
        this->players[2] = new Player("Ahmad", 'A');
        this->players[3] = new Player("Furqan", 'F');
    }
}
#include "Game.h"

// Default Game
Game::Game(){
    turns = 0;
    init_players();
    this->board = new Board(players);
    current_player = players[turns];
}

void Game::start_game(){
    sort_players();
}


Player** Game::get_players(){
    return players;
}


Board* Game::get_board(){
    return board;
}

void Game::roll_dice(){
    int r = board->roll_dies();
    current_player->set_roll(r);
    std::cout << current_player->get_name() << " Rolled a " << current_player->get_roll() << std::endl;
    //move current player
    board->move_pawn(current_player, r);
}

void Game::end_turn(){
    current_player = players[turns++%4];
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

void Game::sort_players(){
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
            std::cout << "Players tied. Roll again to determine turn order." << std::endl;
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


void Game::init_players(){
    this->players = new Player*[4];
    for (int i = 0; i < 4; i++){
        std::string name;
        char pawn;
        std::cout << "Enter Player" << i+1 << " name: ";
        std::cin >> name;
        std::cout << "Enter Player" << i+1 << " pawn: ";
        std::cin >> pawn;
        this->players[i] = new Player(name, pawn);
    }
}
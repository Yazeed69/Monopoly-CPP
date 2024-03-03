#include <iostream>
#include <sstream>
#include "Player.h"
#include "Board.h"
#include "BoardMaster.h"

#include <random>
#include <ctime>

// Function to roll dice and return the total
int rollDice() {
    // Static variables inside the function ensure they are initialized only once
    static std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr))); // Seed with current time
    static std::uniform_int_distribution<int> uni(1, 6); // Uniform distribution for a 6-sided dice

    int dice1 = uni(rng); // Roll the first dice
    int dice2 = uni(rng); // Roll the second dice
    return dice1 + dice2; // Return the total
}



Player* initPlayers(int numOfPlayers){
    std::string line;
    std::cout << "Enter Players Name:" << std::endl;
    std::getline(std::cin, line);
    std::istringstream iss(line);
    std::string* names = new std::string[numOfPlayers];
    for (int i = 0; i < numOfPlayers; i++){
        iss >> names[i];
    }
    Player* players = new Player[numOfPlayers];
    for (int i = 0; i < numOfPlayers; i++){
        players[i].setPlayerName(names[i]);
    }
    return players;
}

void action(Player& player, Board* board){
    int option;
    std::cout << "1.step forward\n2.roll-forward\n3.step backward\n4.roll-backward" << std::endl;
    std::cin >> option;
    int r;
    switch (option){
        case 1:
        board->stepForawrd(player);
        break;
        case 2:
        r = rollDice();
        std::cout << "Rolled " << r << std::endl;
        board->moveForward(player, r);
        break;
        case 3:
        board->stepBackward(player);
        break;
        case 4:
        r = rollDice();
        std::cout << "Rolled " << r << std::endl;
        board->moveBackward(player, r);
        break;
    }
}


int main(){
    BoardMaster* bm = new BoardMaster();
    Board* board = bm->createBoard();

    int numOfPlayers = 4;
    Player* players = initPlayers(numOfPlayers);
    board->initPlayersOnBoard(players, numOfPlayers);
    bm->updateBoard(board);
    board->printBoard();
    int turn = 0;
    Player activePlayer;
    while (true){
        activePlayer = players[turn++%numOfPlayers];
        std::cout << activePlayer.getPlayerName() << "'s Turn" << std::endl;
        action(activePlayer, board);
        bm->updateBoard(board);
        board->printBoard();
    }

    delete [] players;
    delete board;
}

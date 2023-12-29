#include <iostream>
#include <sstream>
#include "Player.h"
#include "Board.h"

int numOfPlayers = 1;

int main(){
    std::cout << "Start of The Game";

    std::cout << "Initialize Players ..." << std::endl;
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
        std::cout << players[i].getPlayerName() << std::endl;
    }

    Board* board = new Board;
    board->printDebugBoard(3);


    delete [] players;
    delete board;
}

#include <iostream>
#include <sstream>
#include "Player.h"
#include "Board.h"
#include "BoardMaster.h"

int numOfPlayers = 1;

int main(){
    std::cout << "Start of The Game" << std::endl;

    BoardMaster* bm = new BoardMaster();

    Board* board = bm->createBoard();
    board->printBoard();
    board->printDetailedBoard();

    delete board;
}

#include <iostream>
#include <sstream>
#include "Player.h"
#include "Board.h"
#include "BoardMaster.h"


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

void action(Player& player, Board* board, BoardMaster* bm){
    int option;
    std::cout << "1.roll dice\n2.end turn\n" << std::endl;
    std::cin >> option;
    int r;
    switch (option){
        case 1:
            r = bm->roll();
            std::cout << "Rolled " << r << std::endl;
            board->moveForward(player, r);
            return;
            break;
        default:
            return;
    }
}


void beforeAction(Player& player, BoardMaster* bm, Board* board){
    std::cout << "You are standing on: " << board->getBoardTiles()[board->returnPlayerLocation(player)]->getTileName() << std::endl;
    std::cout << "1. Roll" << std::endl;
    std::cout << "2. Trade" << std::endl;
    std::cout << "3. Mortgage" << std::endl;
    std::cout << "4. UnMortgage" << std::endl;
    bool rolled = false;
    int option;
    while (!rolled){
        std::cout << "Pick an option: ";
        std::cin >> option;
        switch (option){
            case 1:
                bm->roll();
                bm->updateBoard(board);
                board->printBoard();
            break;
            case 2:
                std::cout << "Trade" << std::endl;
            break;
            case 3:
                std::cout << "Mortgage" << std::endl;
            break;
            case 4:
                std::cout << "UnMortgage" << std::endl;
            break;
        }
    }
}

void afterAction(Player& player, BoardMaster* bm, Board* board){
    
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
        std::cout << activePlayer.getPlayerName() << "'s Turn\n" << std::endl;
        // before roll
        beforeAction(activePlayer,bm,board);
        // after roll
        board->getBoardTiles()[board->returnPlayerLocation(activePlayer)]->action();
    }

    delete [] players;
    delete board;
}

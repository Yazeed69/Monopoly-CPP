#ifndef BOARD_H
#define BOARD_H

#include <string>
#include <iostream>

class Board{
    public:
        Board();
        Board(std::string);
        
        // Main functions for Game
        void editBoard(char, int);
        
        std::string getBoard();
        std::string getDetailedBoard();
        void setBoard(std::string);
        void setDetailedBoard(std::string);
        // print board
        void printBoard();
        void printDetailedBoard();
        void printDebugBoard(int);
    private:
        //both boards should be updated when players move
        std::string board;
        std::string detailedBoard;
};

#endif
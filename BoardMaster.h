#ifndef BOARDMASTER_H
#define BOARDMASTER_H

#include <iostream>
#include <string>
#include <fstream>

#include "Board.h"
#include "GameVariables.h"
#include "Tiles.h"
#include "Dice.h"

class BoardMaster{
    public:
        BoardMaster();
        BoardMaster(std::string);
        // Validate the tile definitions before building the board.
        Board* createBoard();
        void updateBoard(Board*);
        int roll();
        
    private:
        bool isWithinLimit(char, int); // checks if a specific tile exceeds amount
        bool isFileValid(std::string, int&); // checks if text file is valid for the board
        std::string fileName;
        Tile** boardTiles;
        Board* board;
        int size;
        Dice* dices;
        int numOfDices;
};

#endif
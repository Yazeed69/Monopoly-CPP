#ifndef BOARD_H
#define BOARD_H

#include <string>
#include <iostream>
#include <unordered_map>
#include "Player.h"
#include "Tile.h"

class Board{
    public:
        Board();
        Board(Tile**);
        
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
        // player board functions
        void initPlayersOnBoard(Player*, int n);
        int returnPlayerLocation(const Player&) const;
        // player's pawn movement on board
        void stepForawrd(Player&);
        void moveForward(Player&, int); // move player n locations forward.
        void stepBackward(Player&);
        void moveBackward(Player&, int);
        

        // board tiles
        Tile** getBoardTiles();
        void setBoardTiles(Tile** boardTiles);
    private:
        //both boards should be updated when players move
        std::string board;
        std::string detailedBoard;
        Tile** boardTiles;
        std::unordered_map<Player, int> playerLocations;
};

#endif
#include "Board.h"
#include "Tile.h"
#include "Player.h"


Board::Board(){
    
}

Tile* Board::get_tile(unsigned char i) const {
    return tiles[i];
}


void Board::place_pawn() {

}

void Board::step_pawn(unsigned char i) {

}

void Board::move_pawn() {

}

void Board::remove_pawn() {

}

void Board::create_tiles() {
    std::ifstream file("tiles.txt");
    

}
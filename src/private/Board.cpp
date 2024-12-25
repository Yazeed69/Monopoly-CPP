#include "Board.h"


Board::Board(){

}

Tile* Board::get_tile(unsigned char i) {
    return tiles[i];
}

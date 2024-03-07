#include "RailroadTile.h"


RailroadTile::RailroadTile() : Tile(){
    
}

RailroadTile::RailroadTile(std::string name, std::string abbreviation) : Tile(name, abbreviation){
    
}

void RailroadTile::action() {
    std::cout << "Landed on a Railroad. Railroads can be valuable assets." << std::endl;
}

void RailroadTile::desc() {
    std::cout << getTileAbbreviation() << " - Control the rails and increase your income through transportation fees." << std::endl;
}
#include "ChestTile.h"


ChestTile::ChestTile() : Tile(){
    
}

ChestTile::ChestTile(std::string name, std::string abbreviation) : Tile(name, abbreviation){
    
}

void ChestTile::action() {
    std::cout << "Landed on Community Chest. Draw a community chest card." << std::endl;
}

void ChestTile::desc() {
    std::cout << getTileAbbreviation() << " - Draw a community chest card to get a surprise." << std::endl;
}
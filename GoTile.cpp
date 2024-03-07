#include "GoTile.h"


GoTile::GoTile() : Tile(){
    
}

GoTile::GoTile(std::string name, std::string abbreviation) : Tile(name, abbreviation){
    
}

void GoTile::action() {
    std::cout << "Passing GO! Collect $200." << std::endl;
}

void GoTile::desc() {
    std::cout << getTileAbbreviation() << " - The starting point. Collect $200 each time you pass." << std::endl;
}
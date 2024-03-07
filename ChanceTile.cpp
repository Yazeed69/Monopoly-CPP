#include "ChanceTile.h"

ChanceTile::ChanceTile() : Tile(){
    
}

ChanceTile::ChanceTile(std::string name, std::string abbreviation) : Tile(name, abbreviation){
    
}



void ChanceTile::action() {
    std::cout << "Landed on Chance. Draw a chance card." << std::endl;
}

void ChanceTile::desc() {
    std::cout << getTileAbbreviation() << " - Draw a chance card and see what fate has in store for you." << std::endl;
}
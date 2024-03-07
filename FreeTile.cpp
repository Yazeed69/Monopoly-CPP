#include "FreeTile.h"


FreeTile::FreeTile() : Tile(){
    
}

FreeTile::FreeTile(std::string name, std::string abbreviation) : Tile(name, abbreviation){
    
}

void FreeTile::action() {
    std::cout << "Landed on Free Parking. Take a break, no action needed." << std::endl;
}

void FreeTile::desc() {
    std::cout << getTileAbbreviation() << " - Free Parking. Relax for a bit, no action required here." << std::endl;
}
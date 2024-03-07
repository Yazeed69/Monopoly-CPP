#include "TaxTile.h"


TaxTile::TaxTile() : Tile(){
    
}

TaxTile::TaxTile(std::string name, std::string abbreviation) : Tile(name, abbreviation){
    
}

void TaxTile::action() {
    std::cout << "Landed on a Tax tile. Pay your dues to the bank." << std::endl;
}

void TaxTile::desc() {
    std::cout << getTileAbbreviation() << " - It's time to pay taxes. Part with some of your hard-earned cash." << std::endl;
}
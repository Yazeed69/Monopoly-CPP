#include "HybridTile.h"


HybridTile::HybridTile() : Tile(){
    
}

HybridTile::HybridTile(std::string name, std::string abbreviation) : Tile(name, abbreviation){
    
}

void HybridTile::action() {
    std::cout << "Landed on a Hybrid Tile. This could mean anything!" << std::endl;
}

void HybridTile::desc() {
    std::cout << getTileAbbreviation() << " - A mix of opportunities and challenges. Be ready for anything!" << std::endl;
}
#include "UtilityTile.h"


UtilityTile::UtilityTile() : Tile(){
    
}

UtilityTile::UtilityTile(std::string name, std::string abbreviation) : Tile(name, abbreviation){
    
}

void UtilityTile::action() {
    std::cout << "Landed on a Utility. Utilities can be strategic assets." << std::endl;
}

void UtilityTile::desc() {
    std::cout << getTileAbbreviation() << " - Own a utility and charge others for using your services." << std::endl;
}
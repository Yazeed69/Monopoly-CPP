#include "PropertyTile.h"


PropertyTile::PropertyTile() : Tile(){
    
}

PropertyTile::PropertyTile(std::string name, std::string abbreviation, std::string description) : Tile(name, abbreviation){
    this->description = description;
}

std::string PropertyTile::getDescription(){
    return description;
}

void PropertyTile::action() {
    std::cout << "Landed on " << getTileName() << ". Property cost: $" << price << std::endl;
}

void PropertyTile::desc() {
    std::cout << getTileAbbreviation() << " - " << getTileName() << ". Buy this property for $" << price << "." << std::endl;
}
#include "PropertyTile.h"


PropertyTile::PropertyTile() : Tile(){
    
}

PropertyTile::PropertyTile(std::string name, std::string abbreviation, std::string description) : Tile(name, abbreviation){
    this->description = description;
}

std::string PropertyTile::getDescription(){
    return description;
}
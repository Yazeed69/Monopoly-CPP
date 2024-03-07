#include "ToJailTile.h"


ToJailTile::ToJailTile() : Tile(){
    
}

ToJailTile::ToJailTile(std::string name, std::string abbreviation) : Tile(name, abbreviation){
    
}

void ToJailTile::action() {
    std::cout << "Go directly to Jail. Do not pass Go, do not collect $200." << std::endl;
}

void ToJailTile::desc() {
    std::cout << getTileAbbreviation() << " - Head straight to jail. Do not pass Go, do not collect $200." << std::endl;
}
#include "DrawCardTile.h"


DrawCardTile::DrawCardTile(std::string color, std::string name, std::string abbreviation, std::string description, char type0) : Tile (color, name, abbreviation, description) {
    this->type = type;
}


void DrawCardTile::Action(GameContext* context){
    
}
#include "UtilityTile.h"


UtilityTile::UtilityTile(std::string color, std::string name, std::string abbreviation, std::string description, int purchase_price, int mortgage) : Tile (color, name, abbreviation, description){
    this->owner = nullptr;
    this->purchase_price = purchase_price;
    this->mortgage = mortgage;
}

void UtilityTile::Action(GameContext* context){
    
}
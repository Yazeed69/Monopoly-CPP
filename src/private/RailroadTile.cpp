#include "RailroadTile.h"


RailroadTile::RailroadTile(std::string color, std::string name, std::string abbreviation, std::string description, int purchase_price, int mortgage) : Tile (color, name, abbreviation, description) {
    this->owner = nullptr;
    this->purchase_price = purchase_price;
    this->rent = 20;
    this->mortgage = mortgage;
}

void RailroadTile::Action(GameContext* context){
    
}
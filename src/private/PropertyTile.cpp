#include "PropertyTile.h"


PropertyTile::PropertyTile(std::string color, std::string name, std::string abbreviation, std::string description, int purchase_price, int house_price, int* rents, int mortgage) : Tile(color, name, abbreviation, description){
    this->owner = nullptr;
    this->purchase_price = purchase_price;
    this->house_price = house_price;
    this->rents = rents;
    this->mortgage = mortgage;
}
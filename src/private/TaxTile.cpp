#include "TaxTile.h"


TaxTile::TaxTile(std::string color, std::string name, std::string abbreviation, std::string description, int tax_charge) : Tile (color, name, abbreviation, description){
    this->tax_charge = tax_charge; // game variable
}

void TaxTile::Action(GameContext* context){
    
}
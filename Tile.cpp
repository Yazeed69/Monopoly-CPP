#include "Tile.h"

// empty Tile
Tile::Tile(){
    name = "";
    abbreviation = "";
}

Tile::Tile(std::string name, std::string abbreviation){
    this->name = name;
    this->abbreviation = abbreviation;
}

std::string Tile::getTileName(){
    return name;
}

std::string Tile::getTileAbbreviation(){
    return abbreviation;
}

void Tile::setTileName(std::string name){
    this->name = name;
}

void Tile::setTileAbbreviation(std::string abbreviation){
    this->abbreviation = abbreviation;
}
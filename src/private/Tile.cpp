#include "Tile.h"


Tile::Tile(std::string color, std::string name, std::string abbreviation, std::string description){
    this->color = color;
    this->name = name;
    this->abbreviation = getColorCode(this->color) + abbreviation + getColorCode("END");
    this->description = description;
    this->path = "    ";
    this->dpath = "....";
    this->landed_on = 0;
    this->crossed = 0;
}


std::string Tile::get_name(){
    return name;
}

std::string Tile::get_color(){
    return color;
}

std::string Tile::get_path(){
    return path;
}

std::string Tile::get_abbreviation(){
    return abbreviation;
}

void Tile::enterPath(char pawn){
    for (int i = 0; i < path.size(); i++){
        if (path[i] == ' '){
            path[i] = pawn;
            dpath = pawn;
            return;
        }
    }
}

void Tile::exitPath(char pawn){
    for (int i = 0; i < path.size(); i++){
        if (path[i] == pawn){
            path[i] = ' ';
            dpath[i] = '-';
            return;
        }
    }
}
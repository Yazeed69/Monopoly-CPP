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
    this->houses = "  ";
    this->num_of_houses = 0;
}


std::string Tile::get_name(){
    return getColorCode(get_color()) + name + getColorCode("END");
}

std::string Tile::get_color(){
    return color;
}

std::string Tile::get_path(){
    return path;
}

std::string Tile::get_houses(){
    return houses;
}

std::string Tile::get_abbreviation(){
    return getColorCode(get_color()) + abbreviation + getColorCode("END");
}

void Tile::set_abbreviation(std::string abbreviation){
    this->abbreviation = abbreviation;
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


void Tile::build_house() {
    switch(get_num_of_houses()) {
        case 0:
            houses = getColorCode("FREE") + ". " + getColorCode("END");
            break;
        case 1:
            houses = getColorCode("FREE") + ".." + getColorCode("END");
            break;
        case 2:
            houses = getColorCode("FREE") + ":." + getColorCode("END");
            break;
        case 3:
            houses = getColorCode("FREE") + "::" + getColorCode("END");
            break;
        case 4:
            houses = getColorCode("RED") + "HH" + getColorCode("END");
            break;
        default:
            return;
    }
}


int Tile::get_num_of_houses(){
    return num_of_houses;
}
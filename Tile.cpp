#include "Tile.h"

// empty Tile
Tile::Tile(){
    name = "";
    abbreviation = "";
    path = "    ";
    dpath = "....";
    
}

Tile::Tile(std::string name, std::string abbreviation){
    this->name = fixName(name);
    this->abbreviation = abbreviation;
    path = "    ";
    dpath = "....";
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

std::string Tile::getPath(){
    return path;
}

std::string Tile::getDPath(){
    return dpath;
}

void Tile::enterPath(char pawn){
    for (int i = 0; i < path.size(); i++){
        if (path[i] == ' '){
            path[i] = pawn;
            dpath[i] = pawn;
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

void Tile::setPath(std::string path){
    this->path = path;
}

std::string Tile::fixName(std::string name){
    std::stringstream fixed_name;
    for (int i = 0; i < name.length(); i++){
        if (i != 0 && isupper(name[i])){
            if (name[i-1] != '-' && name[i-1] != '&' && name[i-1] != '.' && name[i-1] != '/'){
                fixed_name << " ";
            } 
        } 
        fixed_name << name[i];
    }
    return fixed_name.str();
}

bool isException(char ch) {
    // Check for numerals
    if (isdigit(ch)) return true;
    if (ispunct(ch)) return true;
    // Check for specific punctuation marks and special characters considered as exceptions
    switch(ch) {
        case '-':
        case '&':
        case '.':
        case '/':
        case '(':
        case ')':
        case '[':
        case ']':
        case '{':
        case '}':
        case '\'':
        case '\"':
        case '_':
        case '+':
        case '=':
        case '$':
        case '€':
        case '£':
        case ',':
        case ';':
        case '!':
            return true;
        default:
            return false;
    }
}

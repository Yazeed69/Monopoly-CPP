#include "Tile.h"

Tile::Tile() {
    name = "";
    abbreviation = "";
    desc = "";
    path = "    ";
}

Tile::Tile(const std::string name, const std::string abbreviation, const std::string desc) {
    this->name = name;
    this->abbreviation = abbreviation;
    this->desc = desc;
    path = "    ";
}

std::string Tile::get_name() const {
    return name;
}

std::string Tile::get_abbreviation() const {
    return abbreviation;
}

std::string Tile::get_desc() const {
    return desc;
}

void Tile::set_name(const std::string name) {
    this->name = name;
}

void Tile::set_abbreviation(const std::string abbreviation) {
    this->abbreviation = abbreviation;
}

void Tile::set_desc(const std::string desc) {
    this->desc = desc;
}

std::string Tile::get_path() const {
    return path;
}

void Tile::enter_path(char pawn) {
    for (int i = 0; i < 4; i++) {
        if (path[i] == ' ') {
            path[i] = pawn;
            return;
        }
    }
}

void Tile::exit_path(char pawn) {
    for (int i = 0; i < 4; i++) {
        if (path[i] == pawn) {
            path[i] = ' ';
            return;
        }
    }
}
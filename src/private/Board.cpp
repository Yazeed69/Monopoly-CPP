#include "Board.h"
#include "Player.h"



#include <iostream>

Board::Board(){
    read_board();
}

Tile* Board::get_tile(unsigned int i) const {
    return tiles[i];
}

Tile** Board::get_tiles() const {
    return tiles;
}

std::vector<Street *> Board::get_color_set_assets(const std::string &color) const {
    return color_sets.at(color);
}

void Board::place_pawn(unsigned int i, char pawn) {
    tiles[i]->enter_path(pawn);
}

void Board::step_pawn(unsigned int i, char pawn) {

}

void Board::move_pawn(unsigned int i, char pawn) {

}

void Board::remove_pawn(unsigned int i, char pawn) {

}

std::vector<Street *> Board::get_color_sets(const std::string &color_set) const {
    return color_sets.at(color_set);
}

void Board::read_board() {
    std::ifstream file("src/assets/default-board.txt");
    if (file) {
        tiles = new Tile*[40];
        char type;
        std::string name, abbreviation, color_set, UI_color;
        unsigned int purchase_price, mortgage_value, unmortgage_value;
        unsigned int i = 0;
        while (file >> type >> name >> abbreviation) {
            name = clean_name(name);
            switch (type){
                case 's': {
                    unsigned int build_cost, base_rent, full_set_rent, rent_1_house, rent_2_houses, rent_3_houses, rent_4_houses, rent_hotel;
                    file >> color_set >> purchase_price >> mortgage_value >> unmortgage_value >> build_cost 
                         >> base_rent >> full_set_rent >> rent_1_house >> rent_2_houses >> rent_3_houses 
                         >> rent_4_houses >> rent_hotel >> UI_color;
                    color_set = clean_name(color_set);
                    tiles[i++] = new Street(name, abbreviation, color_set, "...", purchase_price, mortgage_value, 
                                               unmortgage_value, build_cost, base_rent, full_set_rent, rent_1_house, 
                                               rent_2_houses, rent_3_houses, rent_4_houses, rent_hotel, UI_color);
                    color_sets[color_set].push_back(dynamic_cast<Street*>(tiles[i - 1]));

                    break;
                }
                case 'r':
                    file >> color_set >> purchase_price >> mortgage_value >> unmortgage_value >> UI_color;
                    color_set = clean_name(color_set);
                    tiles[i++] = new Railroad(name, abbreviation, color_set, "...", purchase_price, mortgage_value, unmortgage_value, UI_color);
                    break;
                case 'd':
                    bool type;
                    file >> type >> UI_color;
                    tiles[i++] = new Draw(name, abbreviation, "...", type, UI_color);
                    break;
                case 'u':
                    file >> color_set >> purchase_price >> mortgage_value >> unmortgage_value >> UI_color;
                    color_set = clean_name(color_set);
                    tiles[i++] = new Utility(name, abbreviation, color_set, "...", purchase_price, mortgage_value, unmortgage_value, UI_color);
                    break;
                case 't':
                    unsigned int tax;
                    file >> tax >> UI_color;
                    tiles[i++] = new Tax(name, abbreviation, "...", tax, UI_color);
                    break;
                case 'h':
                    file >> UI_color;
                    tiles[i++] = new Hybrid(name, abbreviation, "...", UI_color);
                    break;
                case 'j':
                    file >> UI_color;
                    tiles[i++] = new GoToJail(name, abbreviation, "...", UI_color);
                    break;
                case 'f':
                    file >> UI_color;
                    tiles[i++] = new FreeParking(name, abbreviation, "...", UI_color);
                    break;
                case 'g':
                    file >> UI_color;
                    tiles[i++] = new Go(name, abbreviation, "...", UI_color);
                    break;
            }
        }
    }
}

std::string Board::clean_name(const std::string& input) const {
    std::string result = input;

    // Remove leading and trailing quotes
    if (!result.empty() && result.front() == '"') {
        result.erase(0, 1); // Remove leading quote
    }
    if (!result.empty() && result.back() == '"') {
        result.pop_back(); // Remove trailing quote
    }

    // Replace underscores with spaces
    std::replace(result.begin(), result.end(), '_', ' ');

    return result;
}
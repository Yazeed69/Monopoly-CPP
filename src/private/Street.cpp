#include "Street.h"


Street::Street() : Property() {
    this->hosues = "  ";
    this->num_houses = 0;
    this->build_cost = 0;
    this->base_rent = 0;
    this->full_set_rent = 0;
    this->rent_1_house = 0;
    this->rent_2_houses = 0;
    this->rent_3_houses = 0;
    this->rent_4_houses = 0;
    this->rent_hotel = 0;
}

Street::Street(const std::string& name, const std::string& abbreviation, const std::string& color_set, const std::string& desc, const int purchase_price, const int mortgage_value, const int unmortgage_value, int build_cost, int base_rent, int full_set_rent, int rent_1_house, int rent_2_houses, int rent_3_houses, int rent_4_houses, int rent_hotel, const std::string& UI_color) : Property(name, abbreviation, color_set, desc, purchase_price, mortgage_value, unmortgage_value, UI_color) {
    this->hosues = "  ";
    this->num_houses = 0;
    this->build_cost = build_cost;
    this->base_rent = base_rent;
    this->full_set_rent = full_set_rent;
    this->rent_1_house = rent_1_house;
    this->rent_2_houses = rent_2_houses;
    this->rent_3_houses = rent_3_houses;
    this->rent_4_houses = rent_4_houses;
    this->rent_hotel = rent_hotel;
}

int Street::get_num_houses() const {
    return num_houses;
}

int Street::get_num_hotels() const {
    return num_houses / 5;
}

int Street::get_build_cost() const {
    return build_cost;
}

int Street::get_rent() const {
    return base_rent;
}

const std::string &Street::get_houses() const {
    return hosues;
}

void Street::build() {
    switch (num_houses){
        case 0:
            num_houses++;
            hosues = UI_color + ". " + "\033[0m";
            break;
        case 1:
            num_houses++;
            hosues = UI_color + ".." + "\033[0m";
            break;
        case 2:
            num_houses++;
            hosues = UI_color + ":." + "\033[0m";
            break;
        case 3:
            num_houses++;
            hosues = UI_color + "::" + "\033[0m";
            break;
        case 4:
            num_houses++;
            hosues = UI_color + "HH" + "\033[0m";
            break;
        default:
            return;
    }
}

void Street::sell() {
    switch (num_houses){
        case 1:
            num_houses--;
            hosues = UI_color + "  " + "\033[0m";
            break;
        case 2:
            num_houses--;
            hosues = UI_color + ". " + "\033[0m";
            break;
        case 3:
            num_houses--;
            hosues = UI_color + ".." + "\033[0m";
            break;
        case 4:
            num_houses--;
            hosues = UI_color + ":." + "\033[0m";
            break;
        case 5:
            num_houses--;
            hosues = UI_color + "::" + "\033[0m";
            break;
        default:
            return;
    }
}

Tile_State Street::Action() {
    return ((get_owner()) == nullptr) ? Tile_State::UNOWNED : Tile_State::OWNED_STREET;
}
#include "Railroad.h"


Railroad::Railroad() : Property() {
    rent[0] = 25;
    rent[1] = 50;
    rent[2] = 100;
    rent[3] = 200;
}

Railroad::Railroad(const std::string& name, const std::string abbreviation, const std::string color_set, const std::string desc, const int purchase_price, const int mortgage_value, const int unmortgage_value, const std::string& UI_color) : Property(name, abbreviation, color_set, desc, purchase_price, mortgage_value, unmortgage_value, UI_color) {
    rent[0] = 25;
    rent[1] = 50;
    rent[2] = 100;
    rent[3] = 200;
}

int Railroad::get_rent(int num_railroads) const {
    return rent[num_railroads - 1];
}

Tile_State Railroad::Action() {
    return ((get_owner()) == nullptr) ? Tile_State::UNOWNED : Tile_State::OWNED_RAILROAD;
}
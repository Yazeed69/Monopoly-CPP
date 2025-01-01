#include "Utility.h"


Utility::Utility() : Property() {
    rent_multiplier[0] = 4;
    rent_multiplier[1] = 10;
}

Utility::Utility(const std::string& name, const std::string& abbreviation, const std::string& color_set, const std::string& desc, const int purchase_price, const int mortgage_value, const int unmortgage_value, const std::string& UI_color) : Property(name, abbreviation, color_set, desc, purchase_price, mortgage_value, unmortgage_value, UI_color) {
    rent_multiplier[0] = 4;
    rent_multiplier[1] = 10;
}

int Utility::get_rent(int num_utilities, int roll) const {
    return rent_multiplier[num_utilities - 1] * roll;
}

Tile_State Utility::Action() {
    return ((get_owner()) == nullptr) ? Tile_State::UNOWNED : Tile_State::OWNED_UTILITY;
}
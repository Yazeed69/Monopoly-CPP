#include "Utility.h"


Utility::Utility() : Property() {
    rent_multiplier[0] = 4;
    rent_multiplier[1] = 10;
}

Utility::Utility(const std::string& name, const std::string& abbreviation, const std::string& color_set, const std::string& desc, const unsigned int purchase_price, const unsigned int mortgage_value, const unsigned int unmortgage_value, const std::string& UI_color) : Property(name, abbreviation, color_set, desc, purchase_price, mortgage_value, unmortgage_value, UI_color) {
    rent_multiplier[0] = 4;
    rent_multiplier[1] = 10;
}

unsigned int Utility::get_rent(unsigned int num_utilities, unsigned int roll) const {
    return rent_multiplier[num_utilities - 1] * roll;
}

Tile_State Utility::Action() {
    
}

Tile_State Utility::Action(Player* player) {
    if (get_owner() != nullptr){
        if (player == get_owner()){
            return Tile_State::OWN_PROPERTY;
        } else {
            return Tile_State::OWNED_UTILITY;
        }
    } else {
        return Tile_State::UNOWNED;
    }
}
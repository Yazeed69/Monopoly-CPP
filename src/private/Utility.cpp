#include "Utility.h"


Utility::Utility() : Property() {
    rent_multiplier[0] = 4;
    rent_multiplier[1] = 10;
}

Utility::Utility(const std::string name, const std::string abbreviation, const std::string color_set, const std::string desc, const int purchase_price, const int mortgage_value, const int unmortgage_value) : Property(name, abbreviation, color_set, desc, purchase_price, mortgage_value, unmortgage_value) {
    rent_multiplier[0] = 4;
    rent_multiplier[1] = 10;
}

int Utility::get_rent(int num_utilities, int roll) const {
    return rent_multiplier[num_utilities - 1] * roll;
}
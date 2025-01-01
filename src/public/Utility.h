#ifndef UTILITY_H
#define UTILITY_H

#include "Property.h"

class Utility : public Property {
    public:
        Utility();
        Utility(const std::string& name, const std::string& abbreviation, const std::string& color_set, const std::string& desc, const int purchase_price, const int mortgage_value, const int unmortgage_value, const std::string& UI_color);
    
        int get_rent(int num_utilities, int roll) const;
        Tile_State Action() override;
        
    private:
        int rent_multiplier[2];
};

#endif
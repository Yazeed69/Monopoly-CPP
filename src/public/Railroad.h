#ifndef RAILROAD_H
#define RAILROAD_H

#include "Property.h"

class Railroad : public Property {
    public:
        Railroad();
        Railroad(const std::string& name, const std::string abbreviation, const std::string color_set, const std::string desc, const int purchase_price, const int mortgage_value, const int unmortgage_value, const std::string& UI_color);

        int get_rent(int num_railroads) const;
        Tile_State Action() override;
    private:
        int rent[4];
}; 

#endif
#ifndef STREET_H
#define STREET_H

#include "Property.h"

class Street : public Property {
    public:
        Street();
        Street(const std::string& name, const std::string& abbreviation, const std::string& color_set, const std::string& desc, const int purchase_price, const int mortgage_value, const int unmortgage_value, int build_cost, int base_rent, int full_set_rent, int rent_1_house, int rent_2_houses, int rent_3_houses, int rent_4_houses, int rent_hotel, const std::string& UI_color);
    
        int get_num_houses() const;
        int get_num_hotels() const;
        int get_build_cost() const;
        int get_rent() const;
        
        const std::string& get_houses() const;

        void build();
        void sell();

        Tile_State Action() override;


    private:
        std::string hosues;
        
        int num_houses;
        int build_cost;
        int base_rent;
        int full_set_rent;
        int rent_1_house;
        int rent_2_houses;
        int rent_3_houses;
        int rent_4_houses;
        int rent_hotel;

};

#endif 
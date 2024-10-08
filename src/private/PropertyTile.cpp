#include "PropertyTile.h"
#include "GameContext.h"
#include <iostream>

PropertyTile::PropertyTile(std::string color, std::string name, std::string abbreviation, std::string description, int purchase_price, int house_price, int* rents, int mortgage) : Tile(color, name, abbreviation, description){
    this->owner = nullptr;
    this->houses = 0;
    this->purchase_price = purchase_price;
    this->house_price = house_price;
    this->rents = rents;
    this->mortgage = mortgage;
}


void PropertyTile::Action(GameContext* context){
    int option;
    int valid = 0;
    while (!valid){
        if (owner == nullptr){
            std::cout << "Purchase " << this->get_name() << "? ($" << this->get_house_price() << ")" << std::endl;
            std::cout << "1. Accept     2. Decline" << std::endl;
            std::cin >> option;
            switch(option){
                case 1:
                    if (context->get_player()->get_balance() >= this->get_purchase_price()){
                        context->get_player()->set_balance(context->get_player()->get_balance() - this->get_purchase_price());
                        owner = context->get_player();
                    }
                    valid = 1;
                break;
                case 2:
                    std::cout << "AUCTION !" << std::endl;
                break;
                default:
                    clear_console();
                    context->get_board()->print_board();
                    std::cout << "Purchase " << this->get_name() << "? ($" << this->get_house_price() << ")" << std::endl;
                    std::cout << "1. Accept     2. Decline" << std::endl;
            }
        } else {
            
        }
    }
}
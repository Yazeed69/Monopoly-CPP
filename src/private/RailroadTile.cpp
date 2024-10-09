#include "RailroadTile.h"
#include "GameContext.h"

RailroadTile::RailroadTile(std::string color, std::string name, std::string abbreviation, std::string description, int purchase_price, int mortgage) : Tile (color, name, abbreviation, description) {
    this->owner = nullptr;
    this->purchase_price = purchase_price;
    this->rent = 20;
    this->mortgage = mortgage;
}

Player* RailroadTile::get_owner(){
    return owner;
}

int RailroadTile::get_purchase_price(){
    return purchase_price;
}

int RailroadTile::get_rent(){
    return rent;
}

int RailroadTile::get_mortgage(){
    return mortgage;
}

void RailroadTile::Action(GameContext* context){
    int option;
    int valid = 0;
    if (this->get_owner() == nullptr){
        std::cout << "Purchase " << this->get_name() << "? ($" << this->get_purchase_price() << ")" << std::endl;
        std::cout << "1. Accept     2. Decline" << std::endl;
        while (!valid){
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
                valid = 1;
            break;
                default:
                    clear_console();
                    context->get_board()->print_board();
                    std::cout << "Purchase " << this->get_name() << "? ($" << this->get_purchase_price() << ")" << std::endl;
                    std::cout << "1. Accept     2. Decline" << std::endl;
            }
        }
    } else {
        std::cout << this->get_owner()->get_name() << " Owns " << this->get_name() << ", Pay $" << this->get_rent() << std::endl;
        std::cout << "1. Pay Rent" << std::endl;
        while (!valid){
            std::cin >> option;
            switch(option){
                case 1:
                    if (context->get_player()->get_balance() >= this->get_rent()){
                        context->get_player()->set_balance(context->get_player()->get_balance() - this->get_rent());
                        this->get_owner()->set_balance(this->get_owner()->get_balance() + this->get_rent());
                    }
                    valid = 1;
                break;
                default:
                clear_console();
                context->get_board()->print_board();
                std::cout << this->get_owner()->get_name() << " Owns " << this->get_name() << ", Pay $" << this->get_rent() << std::endl;
                std::cout << "1. Pay Rent" << std::endl;
            }
        }
    }
}
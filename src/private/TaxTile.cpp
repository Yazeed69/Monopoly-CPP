#include "TaxTile.h"
#include "GameContext.h"


TaxTile::TaxTile(std::string color, std::string name, std::string abbreviation, std::string description, int tax_charge) : Tile (color, name, abbreviation, description){
    this->tax_charge = tax_charge; // game variable
}

int TaxTile::get_tax_charge(){
    return tax_charge;
}

void TaxTile::Action(GameContext* context){
    int option;
    int valid = 0;
    std::cout << "You have to pay $" << this->get_tax_charge() << " in taxes!!" << std::endl;
    std::cout << "1. Pay Taxes" << std::endl;
    while (!valid){
        std::cin >> option;
        switch (option){
            case 1:
                if (context->get_player()->get_balance() >= this->get_tax_charge()){
                    context->get_player()->set_balance(context->get_player()->get_balance() - this->get_tax_charge());
                } else {
                    // if player doesn't have money to pay taxes (bankrupt)
                    context->get_board()->clear_player(context->get_player());
                    this->exitPath(context->get_player()->get_pawn());
                }
                valid = 1;
            break;
            default:
                clear_console();
                context->get_board()->print_board();
                std::cout << "You have to pay $" << this->get_tax_charge() << " in taxes!!" << std::endl;
                std::cout << "1. Pay Taxes" << std::endl;
        }
    }
}

void TaxTile::Clear(){
    
}
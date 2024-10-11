#include "FreeTile.h"
#include "GameContext.h"

FreeTile::FreeTile(std::string color, std::string name, std::string abbreviation, std::string description) : Tile(color, name, abbreviation, description){
    
}


void FreeTile::Action(GameContext* context){
    int option;
    int valid = 0;
    std::cout << "Free Parking" << std::endl;
    std::cout << "1. End Turn" << std::endl;
    while (!valid){
        std::cin >> option;
        switch (option){
            case 1:
                valid = 1;
            break;
            default:
                clear_console();
                context->get_board()->print_board();
                std::cout << "Free Parking" << std::endl;
                std::cout << "1. End Turn" << std::endl;
        }
    }
}

void FreeTile::Clear(){
    
}
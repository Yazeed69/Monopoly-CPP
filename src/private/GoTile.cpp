#include "GoTile.h"
#include "GameContext.h"

GoTile::GoTile(std::string color, std::string name, std::string abbreviation, std::string description) : Tile(color, name, abbreviation, description){}

void GoTile::Action(GameContext* context){
    int option;
    int valid = 0;
    std::cout << "You Landed on Go! Collect $200" << std::endl;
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
                std::cout << "You Landed on Go! Collect $200" << std::endl;
                std::cout << "1. End Turn" << std::endl;
        }
    }
}

void GoTile::Clear(){
    
}
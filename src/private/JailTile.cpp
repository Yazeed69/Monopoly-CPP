#include "JailTile.h"
#include "GameContext.h"

JailTile::JailTile(std::string color, std::string name, std::string abbreviation, std::string description) : Tile (color, name,abbreviation, description) {

}


void JailTile::Action(GameContext* context){
    int option;
    int valid = 0;
    std::cout << "You're going to JAIL!" << std::endl;
    std::cout << "1. End Turn" << std::endl;
    while (!valid){
        std::cin >> option;
        switch (option){
            case 1:
                context->get_jail()->send_to_jail(context->get_player()->get_pawn());
                context->send_to_jail();
                valid = 1;
            break;
            default:
                clear_console();
                context->get_board()->print_board();
                std::cout << "You're going to JAIL!" << std::endl;
                std::cout << "1. End Turn" << std::endl;
        }
    }
}

void JailTile::Clear(){
    
}
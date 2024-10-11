#include "DrawCardTile.h"
#include "GameContext.h"

DrawCardTile::DrawCardTile(std::string color, std::string name, std::string abbreviation, std::string description, char type0) : Tile (color, name, abbreviation, description) {
    this->type = type;
}


void DrawCardTile::Action(GameContext* context){
    int option;
    int valid = 0;
    std::cout << "Draw Card" << std::endl;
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
                std::cout << "Draw Card" << std::endl;
                std::cout << "1. End Turn" << std::endl;
        }
    }
}


void DrawCardTile::Clear(){
    
}
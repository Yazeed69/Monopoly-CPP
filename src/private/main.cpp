#include "Game.h"


void print_board(Game& m){
    clear_console();
    m.get_board()->update_board();
    m.get_board()->print_board();
}

void roll_dice(Game& m){
    m.roll_dice();
}

void end_turn(Game& m){
    m.end_turn();
}

int main(){
    Game g(1);
    while (true){
        clear_console();
        g.get_board()->update_board();
        g.get_board()->print_board();
        std::cout << g.get_player()->get_name() << " Turn" << std::endl;
        std::cout << "1. Roll   2. Manage    3. Trade" << std::endl;
        int option;
        int valid = 0;
        while (valid == 0){
            std::cin >> option;
            switch (option){
                case 1:
                    g.roll_dice();
                    clear_console();
                    g.get_board()->update_board();
                    g.get_board()->print_board();
                    std::cout << g.get_player()->get_name() << " Landed on " << g.get_tile()->get_name() << std::endl;
                    g.get_tile()->Action(g.get_context());
                    valid = 1;
                break;
                case 2:
                    std::cout << "Manage";
                    valid = 1;
                break;
                case 3:
                    std::cout << "Trade";
                break;
                default:
                    clear_console();
                    g.get_board()->print_board();
                    std::cout << g.get_player()->get_name() << " Turn" << std::endl;
                    std::cout << "1. Roll   2. Manage    3. Trade" << std::endl;
            }   
        }
        g.end_turn();
    }
}
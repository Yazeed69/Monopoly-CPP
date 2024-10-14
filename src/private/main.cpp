#include "Game.h"

int main(){
    Game g(1);
    while (true){
        clear_console();
        g.get_board()->update_board();
        g.get_board()->print_board();
        int option;
        int valid = 0;
        std::cout << g.get_player()->get_name() << " Turn" << std::endl;
        if (!g.get_player()->get_in_jail()){
            std::cout << "1. Roll    2. Manage    3. Trade" << std::endl;
            while (valid == 0){
                std::cin >> option;
                switch (option){
                    case 1:
                        g.roll_dice();
                        g.move_player();
                        clear_console();
                        g.get_board()->update_board();
                        g.get_board()->print_board();
                        std::cout << g.get_player()->get_name() << " Landed on " << g.get_tile()->get_name() << std::endl;
                        g.get_tile()->Action(g.get_context());
                        valid = 1;
                    break;
                    case 2:
                        std::cout << "Manage" << std::endl;
                        valid = 1;
                    break;
                    case 3:
                        std::cout << "Trade" << std::endl;
                        for (int i = 0; i < Player::get_active_players(); i++){
                            std::cout << g.get_players()[i]->get_name() << std::endl;
                        }
                    break;
                    default:
                        clear_console();
                        g.get_board()->print_board();
                        std::cout << g.get_player()->get_name() << " Turn" << std::endl;
                        std::cout << "1. Roll    2. Manage    3. Trade" << std::endl;
                }   
            }
        } else {
            std::cout << "You are in Jail" << std::endl;
            std::cout << "1. Roll a Double    2. Pay $50    3.Get Out of Jail Free card" << std::endl;
            while (valid == 0){
                std::cin >> option;
                switch (option) {
                    case 1:
                        g.roll_dice();
                        clear_console();
                        g.get_board()->print_board();
                        if (g.get_board()->rolled_double()){
                            std::cout << "YOU ROLLED A DOUBLE!" << std::endl;
                            g.get_context()->relesae_from_jail();
                        } else {
                            std::cout << "You didn't get a double..." << std::endl;
                        }
                        valid = 1;
                        break;
                    case 2:
                        if (g.get_player()->get_balance() >= 50){
                            g.get_player()->set_balance(g.get_player()->get_balance() - 50);
                            std::cout << "You are free." << std::endl;
                            g.get_context()->relesae_from_jail();
                        }
                        valid = 1;
                        break;
                    case 3:
                        std::cout << "You don't have a card" << std::endl;
                        break;
                    default:
                        clear_console();
                        g.get_board()->print_board();
                        std::cout << "You are in Jail" << std::endl;
                        std::cout << "1. Roll a Double    2. Pay $50    3.Get Out of Jail Free card" << std::endl;
                }
            }
        }
        g.end_turn();
    }
}
#include "ConsoleMaster.h"
#include "Game.h"


void start_game(Game& m){
    m.start_game();
    clear_console();
}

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
    Game m;
    start_game(m);
    print_board(m);
    int option;
    while (true){
        std::cin >> option;
        switch (option){
            case 1:
                roll_dice(m);
                print_board(m);
            break;
            case 2:
            break;
        }
        end_turn(m);
    }
}
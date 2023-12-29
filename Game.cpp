#include <iostream>
#include <sstream>
#include "Player.h"


int main(){
    std::cout << "Start of The Game";

    std::cout << "Initialize Players ..." << std::endl;
    std::string line;
    std::cout << "Enter Players Name:" << std::endl;
    std::getline(std::cin, line);
    std::istringstream iss(line);
    std::string* names = new std::string[4];
    for (int i = 0; i < 4; i++){
        iss >> names[i];
    }
    Player* players = new Player[4]{Player(),Player(),Player(),Player()};
    for (int i = 0; i < 4; i++){
        players[i].setPlayerName(names[i]);
        std::cout << players[i].getPlayerName() << std::endl;
    }
}
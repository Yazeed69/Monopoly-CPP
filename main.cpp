#include <iostream>
#include <vector>
#include <string>


struct Player{
    std::string name;
    int money;
    Player(std::string name, int money = 1500){
        this->name = name;
        this->money = money;
    }
};


int main(){
    std::vector<Player> players;
    while (players.size() != 4){
        std::cout << "Enter Player " << players.size()+1 << " name: ";
        std::string player;
        std::cin >> player;
        players.push_back(Player(player));
    }
    for (Player player : players){
        std::cout << player.name << std::endl;
    }

    // Reserve space for tile labels, pawns, dice, cards, and buildings.
    std::string board = 
"       ....  ....................................  ....    \n"
"        FP    KA  ??  IA  IA  BR  AA  VA  WW  MG    {}     \n"
"   .... NA                                          PA ....\n"
"   .... TA                                          NC ....\n"
"   .... CC                                          CC ....\n"
"   .... SP                   5 C                    PA ....\n"
"   .... PR                   ? 4                    SL ....\n"
"   .... VA                                          ?? ....\n"
"   .... SA                                          PP ....\n"
"   .... EC                                          LT ....\n"
"   .... SP                                          BW ....\n"
"        {}    CA  VA  ??  OA  RR  IT  BA  CC  MA    GO     \n"
"       ....  ....................................  ....    \n";


}
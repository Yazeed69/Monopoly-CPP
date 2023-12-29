#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class Player {
    public:
        Player();
        Player(std::string, char);
        Player(std::string, char, int);
        //getters & setters
        std::string getPlayerName();
        char getPlayerPawn();
        int getPlayerMoney();
        void setPlayerName(std::string);
        void setPlayerPawn(char);
        void setPlayerMoney(int);
    private:
        std::string name;
        char pawn;
        int money;
};

#endif
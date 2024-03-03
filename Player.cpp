#include "Player.h"


int Player::nextId = 0;
char Player::pawns[4] = {'$', '@', '&', '%'};


Player::Player(){
    name = "John Doe";
    money = 1500;
    id = nextId++;
    pawn = pawns[id];
}

Player::Player(std::string name, char pawn){
    this->name = name;
    this->pawn = pawn;
    money = 1500;
    id = nextId++;
    pawn = pawns[id];
}

Player::Player(std::string name, char pawn, int money = 1500){
    this->name = name;
    this->pawn = pawn;
    this->money = money;
    pawn = pawns[id];
}

bool Player::operator==(const Player &other) const{
    return id == other.id;
}

int Player::getId() const{
    return id;
}

std::string Player::getPlayerName(){
    return name;
}

char Player::getPlayerPawn(){
    return pawn;
}

int Player::getPlayerMoney(){
    return money;
}

void Player::setPlayerName(std::string name){
    this->name = name;
}

void Player::setPlayerPawn(char pawn){
    this->pawn = pawn;
}

void Player::setPlayerMoney(int money){
    this->money = money;
}

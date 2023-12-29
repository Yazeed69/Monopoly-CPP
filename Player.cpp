#include "Player.h"

Player::Player(){
    name = "John Doe";
    pawn = '~';
    money = 1500;
}

Player::Player(std::string name, char pawn){
    this->name = name;
    this->pawn = pawn;
    money = 1500;
}

Player::Player(std::string name, char pawn, int money = 1500){
    this->name = name;
    this->pawn = pawn;
    this->money = money;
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
#include "Player.h"


Player::Player(std::string name, char pawn){
    this->name = name;
    this->pawn = pawn;
    this->balance = 1500;
    this->roll = 0;
}

std::string Player::get_name(){
    return name;
}

char Player::get_pawn(){
    return pawn;
}

int Player::get_balance(){
    return balance;
}

int Player::get_roll() const{
    return roll;
}

void Player::set_name(std::string name){
    this->name = name;
}

void Player::set_pawn(char pawn){
    this->pawn = pawn;
}

void Player::set_balance(int balance){
    this->balance = balance;
}

void Player::set_roll(int roll){
    this->roll = roll;
}

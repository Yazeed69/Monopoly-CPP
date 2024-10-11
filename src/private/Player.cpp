#include "Player.h"
#include <algorithm>
#include "Tile.h"

Player::Player(std::string name, char pawn){
    this->name = name;
    this->pawn = pawn;
    this->balance = 0;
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

std::vector<Tile *> Player::get_assets(){
    return assets;
}

void Player::add_asset(Tile *asset)
{
    assets.push_back(asset);
}

void Player::remove_asset(Tile* asset){
    auto it = std::find(assets.begin(), assets.end(), asset);
    if (it != assets.end()){
        assets.erase(it);
    } else {
        std::cout << "Asset not found in the vector" << std::endl;
    }
}

void Player::remove_assets(){
    assets.clear();
}

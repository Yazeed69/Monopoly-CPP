#include "Player.h"
#include <algorithm>
#include <sstream>
#include <utility>
#include "Tile.h"


int Player::active_players = 0;

Player::Player(std::string name, char pawn) 
: name(std::move(name)), pawn(pawn), balance(1500), roll(0), in_jail(false){
    active_players++;
}

Player::~Player() {
    active_players--;
}

std::string Player::get_name() const {
    return name;
}

char Player::get_pawn() const {
    return pawn;
}

int Player::get_balance() const {
    return balance;
}

int Player::get_roll() const{
    return roll;
}

bool Player::get_in_jail() const {
    return in_jail;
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

void Player::set_in_jail(bool in_jail){
    this->in_jail = in_jail;
}

std::vector<Tile *>& Player::get_assets(){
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
        std::cerr << "Asset not found in the vector" << std::endl;
    }
}

void Player::remove_assets(){
    for (auto& asset : assets){
        asset->Clear();
    }
    assets.clear();
}

std::string Player::display_assets(){
    std::string assets_string = "";

    for (int i = 0; i < assets.size(); i++){
        assets_string = assets_string + getColorCode(assets[i]->get_color())  + assets[i]->get_abbreviation() + getColorCode("END") +" ";
    }

    return assets_string;

    std::ostringstream oss;
    for (const auto& asset : assets){
        oss << getColorCode(asset->get_color()) << asset->get_abbreviation() << getColorCode("END") << " ";
    }
    return oss.str();
}

int Player::get_active_players() {
    return active_players;
}
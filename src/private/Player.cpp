#include "Player.h"
#include "Tile.h"


int Player::active_players = 0;

Player::Player() {
    active_players++;
    name = "";
    pawn = ' ';
    balance = 0;
    in_jail = false;
    roll = 0;
}

Player::Player(const std::string name, const char pawn, const int balance) {
    active_players++;
    this->name = name;
    this->pawn = pawn;
    this->balance = balance;
    in_jail = false;
    roll = 0;
}

Player::Player(const Player& other) {
    name = other.name;
    pawn = other.pawn;
    balance = other.balance;
    in_jail = other.in_jail;
    roll = other.roll;
    assets = other.assets;
}

Player& Player::operator=(const Player& other) {
    name = other.name;
    pawn = other.pawn;
    balance = other.balance;
    in_jail = other.in_jail;
    roll = other.roll;
    assets = other.assets;
    return *this;
}

Player::Player(Player&& other) noexcept {
    name = other.name;
    pawn = other.pawn;
    balance = other.balance;
    in_jail = other.in_jail;
    roll = other.roll;
    assets = other.assets;
}

Player& Player::operator=(Player&& other) noexcept {
    name = other.name;
    pawn = other.pawn;
    balance = other.balance;
    in_jail = other.in_jail;
    roll = other.roll;
    assets = other.assets;
    return *this;
}

Player::~Player() {
    clear_assets();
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

void Player::set_name(const std::string name) {
    this->name = name;
}

void Player::set_pawn(const char pawn) {
    this->pawn = pawn;
}

void Player::set_balance(const int balance) {
    this->balance = balance;
}

void Player::add_balance(const int balance) {
    this->balance += balance;
}

bool Player::withdraw_balance(const int balance) {
    if (this->balance < balance) {
        return false;
    }
    this->balance -= balance;
    return true;
}

std::vector<Tile*> Player::get_assets() const {
    return assets;
}

bool Player::get_in_jail() const {
    return in_jail;
}

unsigned char Player::get_roll() const {
    return roll;
}

void Player::set_in_jail(const bool in_jail) {
    this->in_jail = in_jail;
}

void Player::set_roll(const unsigned char roll) {
    this->roll = roll;
}

void Player::add_asset(const Tile* asset) {
    assets.push_back(const_cast<Tile*>(asset));
}

void Player::remove_asset(const Tile* asset) {
    assets.erase(std::remove(assets.begin(), assets.end(), const_cast<Tile*>(asset)), assets.end());
}

void Player::clear_assets() {
    assets.clear();
}

std::string Player::assets_string() const {
    std::ostringstream oss;
    for (auto asset : assets) {
        oss << asset->get_abbreviation() << " ";
    }
    return oss.str();
}

int Player::get_active_players() {
    return active_players;
}

bool Player::comparePlayersByRoll(const Player* a, const Player* b) {
    return a->get_roll() < b->get_roll();
}


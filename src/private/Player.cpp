#include "Player.h"
#include "Railroad.h"
#include "Utility.h"
#include "Street.h"

#include <iostream>

unsigned int Player::active_players = 0;

Player::Player() {
    active_players++;
    name = "";
    pawn = ' ';
    balance = 0;
    in_jail = false;
    roll = 0;
    assets = std::vector<Tile*>();
    last_paid_rent = 0;
    last_tax_paid = 0;
    last_roll = 0;
    rolled_double = false;
    bookkeeper = new Bookkeeper();
    num_railroads = 0;
    num_utilities = 0;
    rounds_in_jail = 0;
}

Player::Player(const std::string& name, const char pawn, const unsigned int balance) {
    active_players++;
    this->name = name;
    this->pawn = pawn;
    this->balance = balance;
    in_jail = false;
    roll = 0;
    assets = std::vector<Tile*>();
    last_paid_rent = 0;
    last_tax_paid = 0;
    last_roll = 0;
    rolled_double = false;
    bookkeeper = new Bookkeeper();
    num_railroads = 0;
    num_utilities = 0;
    rounds_in_jail = 0;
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

unsigned int Player::get_balance() const {
    return balance;
}

void Player::set_name(const std::string& name) {
    this->name = name;
}

void Player::set_pawn(const char pawn) {
    this->pawn = pawn;
}

void Player::set_balance(const unsigned int balance) {
    this->balance = balance;
}

void Player::add_balance(const unsigned int balance) {
    this->balance += balance;
}

bool Player::withdraw_balance(const unsigned int balance) {
    if (this->balance < balance) {
        return false;
    }
    this->balance -= balance;
    return true;
}

Bookkeeper* Player::get_bookkeeper() const {
    return bookkeeper;
}

std::vector<Tile*> Player::get_assets() const {
    return assets;
}

bool Player::get_in_jail() const {
    return in_jail;
}

unsigned int Player::get_roll() const {
    return roll;
}

void Player::set_in_jail(const bool in_jail) {
    this->in_jail = in_jail;
}

void Player::set_roll(const unsigned int roll) {
    last_roll = this->roll;
    this->roll = roll;
}

void Player::add_asset(Tile* asset) {
    bookkeeper->add_property(dynamic_cast<Property*>(asset)->get_color_set());
    assets.push_back(asset);
}

void Player::add_asset(Tile* asset, bool& full_set) {
    Property* property = dynamic_cast<Property*>(asset);
    std::string color_set = property->get_color_set();
    if (color_set == "Railroad") {
        num_railroads++;
    } else if (color_set == "Utility") {
        num_utilities++;
    }
    bookkeeper->add_property(color_set);
    assets.push_back(asset);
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

bool Player::get_rolled_double() const {
    return rolled_double;
}

void Player::set_rolled_double(const bool rolled_double) {
    this->rolled_double = rolled_double;
}

const unsigned int Player::get_rounds_in_jail() const {
    return rounds_in_jail;
}

void Player::increment_rounds_in_jail() {
    rounds_in_jail++;
}

void Player::reset_rounds_in_jail() {
    rounds_in_jail = 0;
}

unsigned int Player::get_last_paid_rent() const
{
    return last_paid_rent;
}

unsigned int Player::get_last_tax_paid() const {
    return last_tax_paid;
}

unsigned int Player::get_last_roll() const {
    return last_roll;
}

void Player::set_last_paid_rent(const unsigned int last_paid_rent)
{
    this->last_paid_rent = last_paid_rent;
}

void Player::set_last_tax_paid(const unsigned int last_tax_paid) {
    this->last_tax_paid = last_tax_paid;
}

void Player::set_last_roll(const unsigned int last_roll) {
    this->last_roll = last_roll;
}

void Player::set_draw_card(const std::string &card_text) {
    this->card_text = card_text;
}

std::string Player::get_draw_card() const {
    return card_text;
}

unsigned int Player::get_num_railroads() const
{
    return num_railroads;
}

unsigned int Player::get_num_utilities() const {
    return num_utilities;
}

unsigned int Player::get_active_players() {
    return active_players;
}

bool Player::comparePlayersByRoll(const Player* a, const Player* b) {
    return a->get_roll() < b->get_roll();
}


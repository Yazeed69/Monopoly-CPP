#include "GameContext.h"

GameContext::GameContext() {
    board = new Board();
    players = std::vector<Player*>(4);
    for (int i = 0; i < 4; i++) {
        players[i] = new Player("Player " + std::to_string(i + 1), 'A' + i, 1500);
        players_locations[players[i]] = 0;
        board->place_pawn(0, 'A' + i);
    }
    dies = {new Dice(), new Dice()};
    dies[0]->roll();
    dies[1]->roll();
    current_player = players[0];
    turn = 0;
    current_tile = board->get_tiles()[0];
    chance_index = 0;
    community_chest_index = 0;
    
    create_chance_deck();
    create_community_chest_deck();

    advanced = false;
}

GameContext::~GameContext(){
    delete board;
    for (int i = 0; i < 4; i++) {
        delete players[i];
    }
    delete dies[0];
    delete dies[1];
}

std::vector<Player*> GameContext::get_players() const {
    return players;
}

Player* GameContext::get_current_player() const {
    return current_player;
}

void GameContext::set_current_tile(Tile* tile) {
    current_tile = tile; 
}

std::unordered_map<Player *, unsigned int> GameContext::get_players_locations() const {
    return players_locations;
}

Tile *GameContext::get_current_tile() const {
    return current_tile;
}

Tile** GameContext::get_tiles() const {
    return board->get_tiles();
}

Board* GameContext::get_board() const {
    return board;
}

Dice* GameContext::get_die(unsigned int i) const {
    return dies[i];
}

Tile *GameContext::move_player(unsigned int roll, Game_State& reward) {
    auto it = players_locations.find(current_player);
    if (it != players_locations.end()){
        unsigned int initial_position = it->second%40;
        get_tiles()[initial_position]->exit_path(it->first->get_pawn());
        it->second += roll;
        unsigned int final_position = it->second%40;
        get_tiles()[final_position]->enter_path(it->first->get_pawn());
        if (initial_position + roll >= 40) {
            if ((initial_position + roll)%40 == 0){
                reward = Game_State::LANDED_ON_GO_REWARD;
            } else {
                reward = Game_State::PASSED_GO_REWARD;
            }
        } else {
            reward = Game_State::NO_REWARD;
        }
        return get_tiles()[final_position];
    }
}

/*
next railroad: 5     15       25     35
next Utility:  12       28
broadwalk:  39
st._Charles_Place:  11
Illinois_Avenue:  24
*/


void GameContext::move_player_to_tile(Tile *tile, unsigned int tile_index) {
    unsigned int player_location = players_locations[current_player];
    int distance = tile_index - player_location;
    Game_State reward;
    if (distance > 0){
        distance = ((player_location + (40 + distance))%40)%40;
    } else {
        distance *= -1;
    }
    set_current_tile(move_player(distance, reward));
}

void GameContext::roll_dice(Player *player) {
    dies[0]->roll();
    dies[1]->roll();
    player->set_rolled_double(dies[0]->get_rolled() == dies[1]->get_rolled());
    player->set_roll(dies[0]->get_rolled() + dies[1]->get_rolled());
}

void GameContext::buy_property() {
    Property* property = dynamic_cast<Property*>(current_tile);
    if (property->get_owner() == nullptr) {
        if (current_player->get_balance() >= property->get_purchase_price()) {
            bool full_set = false;
            current_player->add_asset(property, full_set);
            if (full_set) {
                for (int i = 0; i < get_board()->get_color_set_assets(property->get_color_set()).size(); i++){
                    get_board()->get_color_set_assets(property->get_color_set())[i]->set_rent(dynamic_cast<Street*>(property)->get_full_set_rent());
                }
            }
            property->set_owner(current_player);
            current_player->withdraw_balance(property->get_purchase_price());
        }
    }
}

void GameContext::take_to_jail() {
    current_player->set_in_jail(true);
    current_tile->exit_path(current_player->get_pawn());
    dynamic_cast<Hybrid*>(get_tiles()[10])->send_to_jail(current_player->get_pawn());
    players_locations[current_player] = 10;
    set_current_tile(get_tiles()[10]);
}

void GameContext::release_from_jail() {
    current_player->set_in_jail(false);
    current_player->reset_rounds_in_jail();
    players_locations[current_player] = 10;
    dynamic_cast<Hybrid*>(get_tiles()[10])->release_from_jail(current_player->get_pawn());
    get_tiles()[10]->enter_path(current_player->get_pawn());
}

std::string GameContext::draw_chance() {
    return chance_deck[(chance_index++)%chance_deck.size()]();
}

std::string GameContext::draw_community_chest() {
    return community_chest_deck[(community_chest_index++)%community_chest_deck.size()]();
}

const bool GameContext::get_advanced() const {
    return advanced;
}

void GameContext::create_chance_deck() {
    chance_deck = {
        [&]() { return advanceToTile(get_tiles()[5], 5, "Take a trip to Reading Railroad. If you pass GO, collect $200.", true, 200); },
        [&]() { return advanceToNearestUtility(true, 200, "Advance to the nearest utility. If unowned, you may buy it from the bank. If owned, throw dice and pay the owner 10 times the amount thrown."); },
        [&]() { return collect(150, "Your building loan matures. Collect $150."); },
        [&]() { return collect(50, "Bank dividend. Collect $50."); },
        [&]() { return advanceToNearestRailroad(true, 200, "Advance to the nearest railroad. If unowned, you may buy it from the bank. If owned, pay the owner twice the rental to which they are otherwise entitled."); },
        [&]() { return advanceToTile(get_tiles()[39], 39, "Advance to Boardwalk.", false, 0); },
        [&]() { return advanceToTile(get_tiles()[11], 11, "Advance to St. Charles Place. If you pass GO, collect $200.", true, 200); },
        [&]() { return pay(25, "Make general repairs on all your property: For each house, pay $25. For each hotel, pay $100.", false); },
        [&]() { return goToJail("Go to jail. Go directly to jail. Do not pass GO. Do not collect $200."); },
        [&]() { return advanceToGo(200, "Advance to GO. Collect $200."); },
        [&]() { return advanceToTile(get_tiles()[24], 24, "Advance to Illinois Avenue. If you pass GO, collect $200.", true, 200); },
        [&]() { return moveBack(3, "Go back 3 spaces."); },
        [&]() { return pay(15, "Speeding fine. Pay $15.", false); },
        [&]() { return pay(50, "You have been elected Chairman of the Board. Pay each player $50.", true); },
        [&]() { return advanceToNearestRailroad(true, 200, "Advance to the nearest railroad. If unowned, you may buy it from the bank. If owned, pay the owner twice the rental to which they are otherwise entitled."); },
        [&]() { return getOutOfJailFree("Get out of jail free. This card may be kept until needed or sold."); }
    };
    std::shuffle(chance_deck.begin(), chance_deck.end(), std::default_random_engine(std::chrono::system_clock::now().time_since_epoch().count()));
}

void GameContext::create_community_chest_deck() {
    community_chest_deck = {
        [&]() { return collect(20, "You help your neighbor bring in her groceries. She makes you lunch to say thanks! Collect $20."); },
        [&]() { return pay(40, "You should have volunteered for that home improvement project - you would have learned valuable skills! For each house you own, pay $40. For each hotel, pay $115.", false); },
        [&]() { return pay(50, "You buy a few bags of cookies from the school bake sale. Yum! Pay $50.", false); },
        [&]() { return collect(10, "You volunteer at a blood drive. There are free cookies! Collect $10."); },
        [&]() { return collect(200, "You help your neighbors clean up their yards after a storm. Collect $200."); },
        [&]() { return getOutOfJailFree("You rescue a puppy - and you feel rescued, too! Get out of jail free."); },
        [&]() { return collect(25, "You organize a bake sale for your local school. Collect $25."); },
        [&]() { return pay(100, "You go to the local school's car wash fundraiser - but you forget to close your windows! Pay $100.", false); },
        [&]() { return collect(100, "You help build a new school playground - then you get to test the slide! Collect $100."); },
        [&]() { return pay(50, "Your fuzzy friends at the animal shelter will be thankful for your donation. Pay $50.", false); },
        [&]() { return collect(100, "You set aside time every week to hang out with your elderly neighbor - you've heard some amazing stories! Collect $100."); },
        [&]() { return goToJail("Blasting music late at night? Your neighbors do not approve. Go to jail."); },
        [&]() { return collect(100, "You spend the day playing games with kids at a local children's hospital. Collect $100."); },
        [&]() { return advanceToGo(200, "Just when you think you can't go another step, you finish that foot race - and raise money for your local hospital! Advance to GO. Collect $200."); },
        [&]() { return collect(50, "You organize a group to clean up your town's walking path. Collect $50."); },
        [&]() { return collect(10, "You organize a block party so people on your street can get to know each other. Collect $10 from each player."); }
    };
    std::shuffle(community_chest_deck.begin(), community_chest_deck.end(), std::default_random_engine(std::chrono::system_clock::now().time_since_epoch().count()));
}

unsigned int GameContext::get_turn() {
    return turn;
}

void GameContext::next_player() {
    turn = (++turn) % 4; 
    current_player = players[turn];
}


std::string GameContext::collect(unsigned int amount, const std::string& message) {
    advanced = false;
    current_player->add_balance(amount);
    return message;
}

std::string GameContext::pay(unsigned int amount, const std::string& message, bool all_players) {
    advanced = false;
    if (all_players){
        for (auto& player : players){  
            if (current_player->withdraw_balance(amount)){
                player->add_balance(amount);
            } else {
                // Resolve the outstanding payment before advancing the turn.
            }
        }
    } else {
        if (!current_player->withdraw_balance(amount)){
            // Resolve the outstanding payment before advancing the turn.
        }
    }
    return message;
}
std::string GameContext::advanceToTile(Tile* tile, unsigned int tile_index, const std::string& message, bool passGo, unsigned int goBonus) {
    advanced = true;
    move_player_to_tile(tile, tile_index);
    return message;
}
std::string GameContext::advanceToNearestRailroad(bool passGo, unsigned int goBonus, const std::string& message) {
    advanced = true;
    unsigned int player_location = players_locations[current_player];
    if (player_location >= 36 || player_location < 5){
        move_player_to_tile(get_tiles()[5], 5);
    } else if (player_location >= 6 && player_location < 15){
        move_player_to_tile(get_tiles()[15], 15);
    } else if (player_location >= 16 && player_location < 25){
        move_player_to_tile(get_tiles()[25], 25);
    } else if (player_location >= 26 && player_location < 35){
        move_player_to_tile(get_tiles()[35], 35);
    }
     return message;
}
std::string GameContext::advanceToNearestUtility(bool passGo, unsigned int goBonus, const std::string& message) {
    advanced = true;
    unsigned int player_location = players_locations[current_player];
    if (player_location >= 28){
        move_player_to_tile(get_tiles()[12], 12);
    } else {
        move_player_to_tile(get_tiles()[28], 28);
    }
    return message;
}
std::string GameContext::advanceToGo(unsigned int goBonus, const std::string& message) {
    advanced = true;
    unsigned int player_location = players_locations[current_player];
    move_player_to_tile(get_tiles()[0], 0);
    return message;
}
std::string GameContext::goToJail(const std::string& message) {
    take_to_jail();
    return message;
}
std::string GameContext::moveBack(unsigned int spaces, const std::string& message) {
    advanced = true;
    int player_location = players_locations[current_player];
    get_current_tile()->exit_path(current_player->get_pawn());
    players_locations[current_player] = (player_location - spaces)%40;
    return message;
}
std::string GameContext::getOutOfJailFree(const std::string& message) {
    advanced = false;
    return message;
}
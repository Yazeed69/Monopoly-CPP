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


void GameContext::move_player_to_tile(Tile *tile, unsigned int tile_index, bool passGo, unsigned int goBonus) {
    unsigned int player_location = players_locations[current_player];
    unsigned int normalized_target = tile_index % 40;
    unsigned int normalized_start = player_location % 40;
    bool passed_go = passGo && (normalized_target < normalized_start || (normalized_start == 0 && normalized_target == 0));
    if (normalized_target == normalized_start) {
        get_tiles()[normalized_start]->exit_path(current_player->get_pawn());
        get_tiles()[normalized_target]->enter_path(current_player->get_pawn());
        set_current_tile(get_tiles()[normalized_target]);
        return;
    }
    int distance = static_cast<int>(normalized_target) - static_cast<int>(normalized_start);
    if (distance < 0) {
        distance += 40;
    }
    Game_State reward;
    set_current_tile(move_player(distance, reward));
    if (passed_go && goBonus > 0) {
        current_player->add_balance(goBonus);
    }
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
                update_rents_for_color_set(property->get_color_set());
            }
            property->set_owner(current_player);
            current_player->withdraw_balance(property->get_purchase_price());
        }
    }
}

bool GameContext::transfer_property(Player* from, Player* to, Property* property, unsigned int price) {
    if (!from || !to || !property) {
        return false;
    }
    if (property->get_owner() != from) {
        return false;
    }
    if (!to->withdraw_balance(price)) {
        return false;
    }
    from->add_balance(price);
    from->remove_asset(property);
    bool full_set = false;
    to->add_asset(property, full_set);
    property->set_owner(to);
    update_rents_for_color_set(property->get_color_set());
    return true;
}

void GameContext::declare_bankrupt(Player* debtor, Player* creditor) {
    if (!debtor || !debtor->is_active()) {
        return;
    }
    std::vector<Tile*> debtor_assets = debtor->get_assets();
    for (Tile* asset : debtor_assets) {
        Property* property = dynamic_cast<Property*>(asset);
        if (!property) {
            continue;
        }
        debtor->remove_asset(property);
        if (creditor) {
            bool full_set = false;
            creditor->add_asset(property, full_set);
            property->set_owner(creditor);
            update_rents_for_color_set(property->get_color_set());
        } else {
            property->set_owner(nullptr);
            Street* street = dynamic_cast<Street*>(property);
            if (street) {
                street->reset_buildings();
            }
        }
    }
    unsigned int location = players_locations[debtor] % 40;
    get_tiles()[location]->exit_path(debtor->get_pawn());
    debtor->set_active(false);
    debtor->set_balance(0);
}

void GameContext::update_rents_for_color_set(const std::string& color_set) {
    std::vector<Street*> streets = get_board()->get_color_set_assets(color_set);
    if (streets.empty()) {
        return;
    }
    Player* owner = streets[0]->get_owner();
    bool single_owner = owner != nullptr;
    for (Street* street : streets) {
        if (street->get_owner() != owner || street->get_owner() == nullptr) {
            single_owner = false;
            break;
        }
    }
    for (Street* street : streets) {
        if (street->get_num_houses() > 0) {
            continue;
        }
        if (single_owner) {
            street->set_rent(street->get_full_set_rent());
        } else {
            street->set_rent(street->get_base_rent());
        }
    }
}

std::vector<Player*> GameContext::get_active_players() const {
    std::vector<Player*> active_players;
    for (Player* player : players) {
        if (player->is_active()) {
            active_players.push_back(player);
        }
    }
    return active_players;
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
    unsigned int total_players = players.size();
    for (unsigned int i = 0; i < total_players; i++) {
        turn = (++turn) % total_players;
        if (players[turn]->is_active()) {
            current_player = players[turn];
            return;
        }
    }
}


std::string GameContext::collect(unsigned int amount, const std::string& message) {
    advanced = false;
    current_player->add_balance(amount);
    return message;
}

std::string GameContext::pay(unsigned int amount, const std::string& message, bool all_players) {
    advanced = false;
    if (all_players) {
        unsigned int recipient_count = 0;
        for (Player* player : players) {
            if (player != current_player && player->is_active()) {
                recipient_count++;
            }
        }
        unsigned int total_due = amount * recipient_count;
        if (!current_player->withdraw_balance(total_due)) {
            declare_bankrupt(current_player, nullptr);
            return message;
        }
        for (Player* player : players) {
            if (player != current_player && player->is_active()) {
                player->add_balance(amount);
            }
        }
    } else {
        if (!current_player->withdraw_balance(amount)) {
            declare_bankrupt(current_player, nullptr);
        }
    }
    return message;
}
std::string GameContext::advanceToTile(Tile* tile, unsigned int tile_index, const std::string& message, bool passGo, unsigned int goBonus) {
    advanced = true;
    move_player_to_tile(tile, tile_index, passGo, goBonus);
    return message;
}
std::string GameContext::advanceToNearestRailroad(bool passGo, unsigned int goBonus, const std::string& message) {
    advanced = true;
    unsigned int player_location = players_locations[current_player];
    if (player_location >= 36 || player_location < 5){
        move_player_to_tile(get_tiles()[5], 5, passGo, goBonus);
    } else if (player_location >= 6 && player_location < 15){
        move_player_to_tile(get_tiles()[15], 15, passGo, goBonus);
    } else if (player_location >= 16 && player_location < 25){
        move_player_to_tile(get_tiles()[25], 25, passGo, goBonus);
    } else if (player_location >= 26 && player_location < 35){
        move_player_to_tile(get_tiles()[35], 35, passGo, goBonus);
    }
     return message;
}
std::string GameContext::advanceToNearestUtility(bool passGo, unsigned int goBonus, const std::string& message) {
    advanced = true;
    unsigned int player_location = players_locations[current_player];
    if (player_location >= 28){
        move_player_to_tile(get_tiles()[12], 12, passGo, goBonus);
    } else {
        move_player_to_tile(get_tiles()[28], 28, passGo, goBonus);
    }
    return message;
}
std::string GameContext::advanceToGo(unsigned int goBonus, const std::string& message) {
    advanced = true;
    move_player_to_tile(get_tiles()[0], 0, true, goBonus);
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
    int new_location = player_location - static_cast<int>(spaces);
    if (new_location < 0) {
        new_location += 40;
    }
    players_locations[current_player] = static_cast<unsigned int>(new_location);
    get_tiles()[players_locations[current_player]]->enter_path(current_player->get_pawn());
    set_current_tile(get_tiles()[players_locations[current_player]]);
    return message;
}
std::string GameContext::getOutOfJailFree(const std::string& message) {
    advanced = false;
    current_player->add_get_out_of_jail_free_card();
    return message;
}

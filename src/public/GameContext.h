#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include <vector>
#include <array>
#include <iostream>
#include <unordered_map>
#include <functional>

#include "Board.h"
#include "Player.h"
#include "Dice.h"

class Property;

class GameContext {
    public:
        GameContext();
        ~GameContext();

        std::vector<Player*> get_players() const;
        Player* get_current_player() const;
        void set_current_tile(Tile* tile);
        Tile* get_current_tile() const;
        Tile** get_tiles() const;
        std::unordered_map<Player*, unsigned int> get_players_locations() const;
        Board* get_board() const;
        Dice* get_die(unsigned int i) const;

        Tile* move_player(unsigned int roll, Game_State& reward);
        void move_player_to_tile(Tile* tile, unsigned int tile_index, bool passGo, unsigned int goBonus);

        unsigned int get_turn();
        void next_player();

        void roll_dice(Player* player);

        void buy_property();
        bool transfer_property(Player* from, Player* to, Property* property, unsigned int price);
        void declare_bankrupt(Player* debtor, Player* creditor);
        void update_rents_for_color_set(const std::string& color_set);
        std::vector<Player*> get_active_players() const;

        void take_to_jail();
        void release_from_jail();
        
        std::string draw_chance();
        std::string draw_community_chest();

        const bool get_advanced() const;


    private:


        std::string collect(unsigned int amount, const std::string& message);
        std::string pay(unsigned int amount, const std::string& message, bool all_players);
        std::string advanceToTile(Tile* tile, unsigned int tile_index, const std::string& message, bool passGo, unsigned int goBonus);
        std::string advanceToNearestRailroad(bool passGo, unsigned int goBonus, const std::string& message);
        std::string advanceToNearestUtility(bool passGo, unsigned int goBonus, const std::string& message);
        std::string advanceToGo(unsigned int goBonus, const std::string& message);
        std::string goToJail(const std::string& message);
        std::string moveBack(unsigned int spaces, const std::string& message);
        std::string getOutOfJailFree(const std::string& message);


        void create_chance_deck();
        void create_community_chest_deck();

        unsigned int turn;
        Board* board;
        std::vector<Player*> players;
        std::unordered_map<Player*, unsigned int> players_locations;
        
        Player* current_player;
        Tile* current_tile;
        std::array<Dice*, 2> dies;
        std::vector<std::function<std::string()>> community_chest_deck;
        std::vector<std::function<std::string()>> chance_deck;

        unsigned int chance_index;
        unsigned int community_chest_index;

        bool advanced;

};

#endif

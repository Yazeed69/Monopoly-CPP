#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include <vector>
#include <array>
#include <iostream>
#include <unordered_map>


#include "Board.h"
#include "Player.h"
#include "Dice.h"

class GameContext {
    public:
        GameContext();
        ~GameContext();

        std::vector<Player*> get_players() const;
        Player* get_current_player() const;
        void set_current_tile(Tile* tile);
        Tile* get_current_tile() const;
        Tile** get_tiles() const;
        std::unordered_map<Player*, int> get_players_locations() const;
        Board* get_board() const;
        Dice* get_die(unsigned int i) const;

        Tile* move_player(unsigned int roll, Game_State& reward);

        unsigned int get_turn();
        void next_player();

        void roll_dice(Player* player);

        void buy_property();

        void take_to_jail();
        void release_from_jail();
        

    private:
        unsigned int turn;
        Board* board;
        std::vector<Player*> players;
        std::unordered_map<Player*, int> players_locations;
        
        Player* current_player;
        Tile* current_tile;
        std::array<Dice*, 2> dies;

};

#endif
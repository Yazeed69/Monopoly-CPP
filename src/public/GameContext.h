#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include "Player.h"
#include "Board.h"


class GameContext{
    public:
        GameContext(Board* board, Player** players);
        void update_context(Player* player);
        void ref_jail_tile(HybridTile* jail);
        void send_to_jail();
        void relesae_from_jail();
        HybridTile* get_jail();
        Board* get_board();
        Player* get_player();
        Player** get_players();
    private:
        Board* board;
        Player* current_player;
        Player** players;
        HybridTile* jail;
        std::unordered_map<Player*, int*> players_stats;
};


#endif
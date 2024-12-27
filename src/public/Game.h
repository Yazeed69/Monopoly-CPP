#ifndef GAME_H
#define GAME_H

#include <random>
#include <chrono>

class GameContext;
class Tile;
class Dice;
class Player;

class Game {
    public:
        Game();
        
        GameContext* get_context() const;

        void move_player();
        void end_turn();        

    private:
        GameContext* context;
        Player* player;
        Tile* tile;
};

#endif
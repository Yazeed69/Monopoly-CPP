#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>

class Tile;

class Player{
    public:
        Player(std::string name, char pawn);

        std::string get_name();
        char get_pawn();
        int get_balance();
        int get_roll() const;

        void set_name(std::string name);
        void set_pawn(char pawn);
        void set_balance(int balance);
        void set_roll(int roll);

        std::vector<Tile*> get_assets();
        void add_asset(Tile* asset);
        void remove_asset(Tile* asset);
        void remove_assets();


        static bool comparePlayersByRoll(const Player* a, const Player* b) {
            return a->get_roll() > b->get_roll();
        }

    private:
        std::vector<Tile*> assets;
        std::string name;
        char pawn;
        int balance;
        int roll; // used to store rolled value by player
};

#endif
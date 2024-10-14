#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>

class Tile;

class Player{
    public:
        Player(std::string name, char pawn);
        ~Player();
        std::string get_name() const;
        char get_pawn() const;
        int get_balance() const;
        int get_roll() const;
        bool get_in_jail() const;

        void set_name(std::string name);
        void set_pawn(char pawn);
        void set_balance(int balance);
        void set_roll(int roll);
        void set_in_jail(bool in_jail);

        std::vector<Tile*>& get_assets();
        void add_asset(Tile* asset);
        void remove_asset(Tile* asset);
        void remove_assets();

        std::string display_assets();  

        static int get_active_players();

        static bool comparePlayersByRoll(const Player* a, const Player* b) {
            return a->get_roll() > b->get_roll();
        }

    private:
        static int active_players;
        std::vector<Tile*> assets;
        std::string name;
        char pawn;
        int balance;
        int roll; // used to store rolled value by player
        bool in_jail;
};

#endif
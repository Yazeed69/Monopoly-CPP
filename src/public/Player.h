#ifndef PLAYER_H
#define PLAYER_h

#include <string>
#include <vector>
#include <algorithm>
#include <sstream>

class Tile;

class Player {
    public:
        Player();
        Player(const std::string name, const char pawn, const int balance);
        Player(const Player& other);
        Player& operator=(const Player& other);
        Player(Player&& other) noexcept;
        Player& operator=(Player&& other) noexcept;
        ~Player();

        std::string get_name() const;
        char get_pawn() const;
        int get_balance() const;

        void set_name(const std::string name);
        void set_pawn(const char pawn);

        void set_balance(const int balance);
        void add_balance(const int balance);
        bool withdraw_balance(const int balance);

        std::vector<Tile*> get_assets() const;
        bool get_in_jail() const;
        unsigned char get_roll() const;

        void set_in_jail(const bool in_jail);
        void set_roll(const unsigned char roll);

        void add_asset(const Tile* asset);
        void remove_asset(const Tile* asset);
        void clear_assets();
        std::string assets_string() const;

        static int get_active_players();
        static bool comparePlayersByRoll(const Player* a, const Player* b);

    private:
        static int active_players;
        std::string name;
        char pawn;
        int balance;

        std::vector<Tile*> assets;
        bool in_jail;
        unsigned char roll;
};

#endif
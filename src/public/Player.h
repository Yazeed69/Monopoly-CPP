#ifndef PLAYER_H
#define PLAYER_h

#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <unordered_map>


class Tile;
class Property;
class Bookkeeper;


class Player {
    public:
        Player();
        Player(const std::string& name, const char pawn, const int balance);
        Player(const Player& other);
        Player& operator=(const Player& other);
        Player(Player&& other) noexcept;
        Player& operator=(Player&& other) noexcept;
        ~Player();

        std::string get_name() const;
        char get_pawn() const;
        int get_balance() const;

        void set_name(const std::string& name);
        void set_pawn(const char pawn);

        void set_balance(const int balance);
        void add_balance(const int balance);
        bool withdraw_balance(const int balance);

        std::vector<Tile*> get_assets() const;
        bool get_in_jail() const;
        unsigned int get_roll() const;

        void set_in_jail(const bool in_jail);
        void set_roll(const unsigned int roll);

        void add_asset(Tile* asset);
        void remove_asset(const Tile* asset);
        void clear_assets();
        std::string assets_string() const;

        bool get_rolled_double() const;
        void set_rolled_double(const bool rolled_double);

        unsigned int get_last_paid_rent() const;
        unsigned int get_last_tax_paid() const;
        unsigned int get_last_roll() const;
        void set_last_paid_rent(const unsigned int last_paid_rent);
        void set_last_tax_paid(const unsigned int last_tax_paid);
        void set_last_roll(const unsigned int last_roll);


        static int get_active_players();
        static bool comparePlayersByRoll(const Player* a, const Player* b);

    private:
        static int active_players;
        std::string name;
        char pawn;
        int balance;

        Bookkeeper* bookkeeper;

        std::vector<Tile*> assets;
        std::unordered_map<std::string, int> color_set_tracker;
        bool in_jail;
        bool rolled_double;
        unsigned int roll;
        unsigned int last_paid_rent;
        unsigned int last_tax_paid;  
        unsigned int last_roll;


};

#endif
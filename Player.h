#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <functional> // for std::hash


class Player {
    public:
        Player();
        Player(std::string, char);
        Player(std::string, char, int);
        // equality comparison operator
        bool operator==(const Player &other) const;
        //getters & setters
        int getId() const;
        std::string getPlayerName();
        char getPlayerPawn();
        int getPlayerMoney();
        void setPlayerName(std::string);
        void setPlayerPawn(char);
        void setPlayerMoney(int);
    private:
        static char pawns[4];
        int id; // used for hashing
        static int nextId;
        std::string name;
        char pawn;
        int money;
};

namespace std{
    template<>
    struct hash<Player> {
        size_t operator()(const Player& player) const {
            return hash<int>()(player.getId());
        }
    };
}

#endif
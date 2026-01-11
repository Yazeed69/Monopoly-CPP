#ifndef STATE_H
#define STATE_H

enum class State {
    NORMAL,
    JAIL,
    JAIL_LAST_ROUND
};

// after landing on a tile the tile will process its own state
enum class Tile_State {
    UNOWNED,
    OWN_PROPERTY,
    OWNED_STREET,
    OWNED_RAILROAD,
    OWNED_UTILITY,
    MORTGAGED,
    HYBRID,
    DRAW_CC,
    DRAW_CHANCE,
    TAX,
    FREE,
    FREE_POT,
    TO_JAIL,
    GO
};



enum class Manage_Assets_State {
    BUILD_SUCCESS,
    BUILD_FAIL_NO_MONEY,
    BUILD_FAIL_NOT_EQUAL_BUILDINGS,
    BUILD_FAIL_MAX_BUILDINGS,
    NULL_STATE
};


enum class Game_State {
    PASSED_GO_REWARD,
    LANDED_ON_GO_REWARD,
    NO_REWARD,
    MANAGE_ASSETS,
    TRADE,
    RESET_STATE,
    PAID_JAIL_FINE
};

// after the player reaction/action to the tile the player will get a end turn state where they are told what happened : you bought property {continue} and swapped to next turn etc...
enum class End_Turn_State {
    BOUGHT_PROPERTY,
    PASSED_ON_PROPERTY,
    PAYED_RENT,
    PAYED_TAX,
    FREE_POT,
    TO_JAIL,
    CONTINUE,
    BANKRUPT
};


#endif

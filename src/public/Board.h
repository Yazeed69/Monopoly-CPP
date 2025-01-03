#ifndef BOARD_H
#define BOARD_H

#include <fstream>
#include <unordered_map>


#include "Tile.h"
#include "Street.h"
#include "Railroad.h"
#include "Draw.h"
#include "Utility.h"
#include "Tax.h"
#include "GoToJail.h"
#include "Hybrid.h"
#include "FreeParking.h"
#include "GoToJail.h"
#include "Go.h"

class Board {
    public:
        Board();

        Tile* get_tile(unsigned int i) const;
        Tile** get_tiles() const;
        std::vector<Street*> get_color_set_assets(const std::string& color) const;

        void read_board();

        void place_pawn(unsigned int i, char pawn);
        void step_pawn(unsigned int i, char pawn);
        void move_pawn(unsigned int i, char pawn);
        void remove_pawn(unsigned int i, char pawn);

        std::vector<Street*> get_color_sets(const std::string& color_set) const;
        

    private:
        std::string clean_name(const std::string& input) const;
        Tile** tiles;
        std::unordered_map<std::string, std::vector<Street*>> color_sets;

};;

#endif
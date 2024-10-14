#include "HybridTile.h"
#include "GameContext.h"


HybridTile::HybridTile(std::string color, std::string name, std::string abbreviation, std::string description) : Tile (color, name, "    {}", description){
    this->players_in_jail = 0;
    pawns_in_jail = "";
}

std::string HybridTile::get_abbreviation(){
    return getColorCode(get_color()) + return_jail() + getColorCode("END");
}

std::string HybridTile::return_jail(){
    std::string gap(max_players_in_jail - players_in_jail, ' ');
    return gap + "{" + pawns_in_jail + "}";
}

/*
    {}
   {y}
  {ym}
 {ymh}
{ymho}
*/

void HybridTile::send_to_jail(char pawn){
    pawns_in_jail += pawn;
    players_in_jail++;
}

void HybridTile::release(char pawn){
    size_t pos = pawns_in_jail.find(pawn);
    if (pos != std::string::npos){
        pawns_in_jail.erase(pos, 1);
        players_in_jail--;
    }
}


void HybridTile::Action(GameContext* context){

}

void HybridTile::Clear(){
    
}
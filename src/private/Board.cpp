#include "Board.h"
#include <algorithm>


Board::Board(Player** players){
    this->players = players;
    this->dies = new Dice[2];
    this->valid = is_File_Valid("src/assets/default.txt");
    if (valid){
        create_board();
    }
    place_players_on_board();
}


void Board::create_board(){
    this->board = 
"       " +  tiles[20]->get_path()+ "  " +  tiles[21]->get_path()+  tiles[22]->get_path()+  tiles[23]->get_path()+  tiles[24]->get_path()+  tiles[25]->get_path()+  tiles[26]->get_path()+  tiles[27]->get_path()+  tiles[28]->get_path()+  tiles[29]->get_path()+ "  " +  tiles[30]->get_path()+ "    \n"+
"        " + tiles[20]->get_abbreviation()+ "    " +  tiles[21]->get_abbreviation()+ "  " +  tiles[22]->get_abbreviation()+ "  " +  tiles[23]->get_abbreviation()+ "  " +  tiles[24]->get_abbreviation()+ "  " +  tiles[25]->get_abbreviation()+ "  " +  tiles[26]->get_abbreviation()+ "  " +  tiles[27]->get_abbreviation()+ "  " +  tiles[28]->get_abbreviation()+ "  " +  tiles[29]->get_abbreviation()+ "    " +  tiles[30]->get_abbreviation() + "     \t\t" + players[0]->get_name() + " (" + players[0]->get_pawn() + ")\n"+
"   " +  tiles[19]->get_path()+ " " +  tiles[19]->get_abbreviation()+ "                                          " +  tiles[31]->get_abbreviation()+ " " +  tiles[31]->get_path()+ "\t\t$" + std::to_string(players[0]->get_balance()) +"\n"+
"   " +  tiles[18]->get_path()+ " " +  tiles[18]->get_abbreviation()+ "                                          " +  tiles[32]->get_abbreviation()+ " " +  tiles[32]->get_path()+ "\n"+
"   " +  tiles[17]->get_path()+ " " +  tiles[17]->get_abbreviation()+ "                                          " +  tiles[33]->get_abbreviation()+ " " +  tiles[33]->get_path()+ "\t\t" + players[1]->get_name() + " (" + players[1]->get_pawn() + ")\n"+
"   " +  tiles[16]->get_path()+ " " +  tiles[16]->get_abbreviation()+ "                   " + std::to_string(dies[0].get_rolled()) + " " + "C                    " + tiles[34]->get_abbreviation()+ " " +  tiles[34]->get_path()+ "\t\t$" + std::to_string(players[0]->get_balance()) + "\n"+
"   " +  tiles[15]->get_path()+ " " +  tiles[15]->get_abbreviation()+ "                   ?" + " " + std::to_string(dies[1].get_rolled()) + "                    " + tiles[35]->get_abbreviation()+ " " +  tiles[35]->get_path()+ "\n"+
"   " +  tiles[14]->get_path()+ " " +  tiles[14]->get_abbreviation()+ "                                          " +  tiles[36]->get_abbreviation()+ " " +  tiles[36]->get_path()+ "\t\t" + players[2]->get_name() + " (" + players[2]->get_pawn() + ")\n"+
"   " +  tiles[13]->get_path()+ " " +  tiles[13]->get_abbreviation()+ "                                          " +  tiles[37]->get_abbreviation()+ " " +  tiles[37]->get_path()+ "\t\t$" + std::to_string(players[1]->get_balance()) + "\n"+
"   " +  tiles[12]->get_path()+ " " +  tiles[12]->get_abbreviation()+ "                                          " +  tiles[38]->get_abbreviation()+ " " +  tiles[38]->get_path()+ "\n"+
"   " +  tiles[11]->get_path()+ " " +  tiles[11]->get_abbreviation()+ "                                          " +  tiles[39]->get_abbreviation()+ " " +  tiles[39]->get_path()+ "\t\t" + players[3]->get_name() + " (" + players[3]->get_pawn() + ")\n"+
"        " +  tiles[10]->get_abbreviation()+ "    " +  tiles[9]->get_abbreviation()+ "  " +  tiles[8]->get_abbreviation()+ "  " +  tiles[7]->get_abbreviation()+ "  " +  tiles[6]->get_abbreviation()+ "  " +  tiles[5]->get_abbreviation()+ "  " +  tiles[4]->get_abbreviation()+ "  " +  tiles[3]->get_abbreviation()+ "  " +  tiles[2]->get_abbreviation()+ "  " +  tiles[1]->get_abbreviation()+ "    " +  tiles[0]->get_abbreviation()+ "     \t\t$" + std::to_string(players[3]->get_balance()) + "\n"+
"       " +  tiles[10]->get_path()+ "  " +  tiles[9]->get_path()+  tiles[8]->get_path()+  tiles[7]->get_path()+  tiles[6]->get_path()+  tiles[5]->get_path()+  tiles[4]->get_path()+  tiles[3]->get_path()+  tiles[2]->get_path()+  tiles[1]->get_path()+ "  " +  tiles[0]->get_path()+ "    \n";
}

void Board::update_board(){
    this->board = 
"       " +  tiles[20]->get_path()+ "  " +  tiles[21]->get_path()+  tiles[22]->get_path()+  tiles[23]->get_path()+  tiles[24]->get_path()+  tiles[25]->get_path()+  tiles[26]->get_path()+  tiles[27]->get_path()+  tiles[28]->get_path()+  tiles[29]->get_path()+ "  " +  tiles[30]->get_path()+ "    \n"+
"        " + tiles[20]->get_abbreviation()+ "    " +  tiles[21]->get_abbreviation()+ "  " +  tiles[22]->get_abbreviation()+ "  " +  tiles[23]->get_abbreviation()+ "  " +  tiles[24]->get_abbreviation()+ "  " +  tiles[25]->get_abbreviation()+ "  " +  tiles[26]->get_abbreviation()+ "  " +  tiles[27]->get_abbreviation()+ "  " +  tiles[28]->get_abbreviation()+ "  " +  tiles[29]->get_abbreviation()+ "    " +  tiles[30]->get_abbreviation() + "     \t\t" + players[0]->get_name() + " (" + players[0]->get_pawn() + ")\n"+
"   " +  tiles[19]->get_path()+ " " +  tiles[19]->get_abbreviation()+ "                                          " +  tiles[31]->get_abbreviation()+ " " +  tiles[31]->get_path()+ "\t\t$" + std::to_string(players[0]->get_balance()) +"\n"+
"   " +  tiles[18]->get_path()+ " " +  tiles[18]->get_abbreviation()+ "                                          " +  tiles[32]->get_abbreviation()+ " " +  tiles[32]->get_path()+ "\n"+
"   " +  tiles[17]->get_path()+ " " +  tiles[17]->get_abbreviation()+ "                                          " +  tiles[33]->get_abbreviation()+ " " +  tiles[33]->get_path()+ "\t\t" + players[1]->get_name() + " (" + players[1]->get_pawn() + ")\n"+
"   " +  tiles[16]->get_path()+ " " +  tiles[16]->get_abbreviation()+ "                   " + std::to_string(dies[0].get_rolled()) + " " + "C                    " + tiles[34]->get_abbreviation()+ " " +  tiles[34]->get_path()+ "\t\t$" + std::to_string(players[1]->get_balance()) + "\n"+
"   " +  tiles[15]->get_path()+ " " +  tiles[15]->get_abbreviation()+ "                   ?" + " " + std::to_string(dies[1].get_rolled()) + "                    " + tiles[35]->get_abbreviation()+ " " +  tiles[35]->get_path()+ "\n"+
"   " +  tiles[14]->get_path()+ " " +  tiles[14]->get_abbreviation()+ "                                          " +  tiles[36]->get_abbreviation()+ " " +  tiles[36]->get_path()+ "\t\t" + players[2]->get_name() + " (" + players[2]->get_pawn() + ")\n"+
"   " +  tiles[13]->get_path()+ " " +  tiles[13]->get_abbreviation()+ "                                          " +  tiles[37]->get_abbreviation()+ " " +  tiles[37]->get_path()+ "\t\t$" + std::to_string(players[2]->get_balance()) + "\n"+
"   " +  tiles[12]->get_path()+ " " +  tiles[12]->get_abbreviation()+ "                                          " +  tiles[38]->get_abbreviation()+ " " +  tiles[38]->get_path()+ "\n"+
"   " +  tiles[11]->get_path()+ " " +  tiles[11]->get_abbreviation()+ "                                          " +  tiles[39]->get_abbreviation()+ " " +  tiles[39]->get_path()+ "\t\t" + players[3]->get_name() + " (" + players[3]->get_pawn() + ")\n"+
"        " +  tiles[10]->get_abbreviation()+ "    " +  tiles[9]->get_abbreviation()+ "  " +  tiles[8]->get_abbreviation()+ "  " +  tiles[7]->get_abbreviation()+ "  " +  tiles[6]->get_abbreviation()+ "  " +  tiles[5]->get_abbreviation()+ "  " +  tiles[4]->get_abbreviation()+ "  " +  tiles[3]->get_abbreviation()+ "  " +  tiles[2]->get_abbreviation()+ "  " +  tiles[1]->get_abbreviation()+ "    " +  tiles[0]->get_abbreviation()+ "     \t\t$" + std::to_string(players[3]->get_balance()) + "\n"+
"       " +  tiles[10]->get_path()+ "  " +  tiles[9]->get_path()+  tiles[8]->get_path()+  tiles[7]->get_path()+  tiles[6]->get_path()+  tiles[5]->get_path()+  tiles[4]->get_path()+  tiles[3]->get_path()+  tiles[2]->get_path()+  tiles[1]->get_path()+ "  " +  tiles[0]->get_path()+ "    \n";
}

void Board::print_board(){
    this->update_board();
    std::cout << board << std::endl;
}

bool Board::is_Within_Limits(char type, int count){
    switch (type){
        case 'p':
            return count <= MAX_PROPERTY;
        case 'r':
            return count <= MAX_RAILROAD;
        case 'c':
            return count <= MAX_CHEST;
        case '?':
            return count <= MAX_CHANCE;
        case 'u':
            return count <= MAX_UTILITY;
        case 't':
            return count <= MAX_TAX;
        case 'h':
            return count <= MAX_HYBRID;
        case 'f':
            return count <= MAX_FREE;
        case 'j':
            return count <= MAX_JAIL;
        case 'g':
            return count <= MAX_GO;
        default:
            return false;
    }
}

bool Board::is_File_Valid(std::string file_name){
    std::ifstream file(file_name);
    std::ifstream temp(file_name);
    int i = 0;
    int size = 0;
    if (file){
        std::string line;
        while (std::getline(temp, line)){
            size++;
        }
        tiles = new Tile*[size];
        char type;
        int gTiles = 0, pTiles = 0, rrTiles = 0, uTiles = 0, tTiles = 0, cTiles = 0, ccTiles = 0, hTiles = 0, jTiles = 0, fTiles = 0;
        std::string color, name, abbreviation, description;
        while (file >> type >> color >> name >> abbreviation){
            switch (type){
                case 'g':
                    if (i != 0){return false;} // not first tile
                    if (!is_Within_Limits('g', ++gTiles)){return false;} // too many Go Tiles
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new GoTile(color, name, abbreviation, description);
                break;
                case 'p': {
                    if (!is_Within_Limits('p', ++pTiles)){return false;}
                    int purchase_price, house_price, mortgage;
                    int* rents = new int[5];
                    file >> purchase_price >> house_price >> rents[0] >> rents[1] >> rents[2] >> rents[3] >> rents[4] >> mortgage;
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new PropertyTile(color, name, abbreviation, description, purchase_price, house_price, rents, mortgage);
                }
                break;
                case 'r': {
                    if (!is_Within_Limits('r', ++rrTiles)){return false;}
                    int purchase_price, mortgage;
                    file >> purchase_price >> mortgage;
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new RailroadTile(color, name, abbreviation, description, purchase_price, mortgage);
                }   
                break;
                case 'u': {
                    if (!is_Within_Limits('u', ++uTiles)){return false;}
                    int purchase_price, mortgage;
                    file >> purchase_price >> mortgage;
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new UtilityTile(color, name, abbreviation, description, purchase_price, mortgage);
                }    
                break;
                case 't': {
                    if (!is_Within_Limits('t', ++tTiles)){return false;}
                    int tax_charge;
                    file >> tax_charge;
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new TaxTile(color, name, abbreviation, description, tax_charge);
                }
                break;
                case '?': {
                    if (!is_Within_Limits('?', ++cTiles)){return false;}
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new DrawCardTile(color, name, abbreviation, description, type);
                }
                break;
                case 'c': {
                    if (!is_Within_Limits('c', ++ccTiles)){return false;}
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new DrawCardTile(color, name, abbreviation, description, type);
                }
                break;
                case 'h': {
                    if (!is_Within_Limits('h', ++hTiles)){return false;}
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new HybridTile(color, name, abbreviation, description);
                }
                break;
                case 'j': {
                    if (!is_Within_Limits('j', ++jTiles)){return false;}
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new JailTile(color, name, abbreviation, description);
                }
                break;
                case 'f': {
                    if (!is_Within_Limits('f', ++fTiles)){return false;}
                    std::getline(file >> std::ws, description);
                    tiles[i++] = new FreeTile(color, name, abbreviation, description);
                }
                break;
            }
        }
    } else {
        std::cerr << "File doesn't Exist" << std::endl;
    }
    return true;
}

void Board::place_players_on_board(){
    for (int i = 0; i < 4; i++){
        player_locations[players[i]] = 0;
        tiles[0]->enterPath(players[i]->get_pawn());
    }
}

int Board::roll_dies(){
    dies[0].roll();
    dies[1].roll();
    return dies[0].get_rolled() + dies[1].get_rolled(); 
}

void Board::clear_player(Player* player){
    for (int i = 0; i < player->get_assets().size(); i++){
        player->get_assets()[i]->Clear();
    }
    remove_player(player);
}

// Player removal changes the indices used to render the board.

void Board::remove_player(Player* player){
    int index = -1;
    for (int i = 0; i < players_size; i++){
        if (players[i] == player){
            index = i;
            break;
        }
    }

    if (index == -1){
        std::cout << "Player not found" << std::endl;
        return;
    }

    for (int i = index; i < players_size - 1; i++){
        players[i] = players[i+1];
    }

    Player** new_players = new Player*[players_size - 1];
    for (int i = 0; i < players_size - 1; i++){
        new_players[i] = players[i];
    }

    delete player;
    player = nullptr;

    delete [] players;
    players = new_players;

    players_size--;
}

Tile* Board::move_pawn(Player* player, int n){
    auto it = player_locations.find(player);
    if (it != player_locations.end()){
        tiles[it->second%40]->exitPath(it->first->get_pawn());
        it->second += n;
        tiles[it->second%40]->enterPath(it->first->get_pawn());
        return tiles[it->second%40];
    }
    return nullptr;
}

void Board::step_pawn(Player* player){
    auto it = player_locations.find(player);
    if (it != player_locations.end()){
        tiles[it->second%40]->exitPath(it->first->get_pawn());
        it->second += 1;
        tiles[it->second%40]->enterPath(it->first->get_pawn());
    }
    return;
}

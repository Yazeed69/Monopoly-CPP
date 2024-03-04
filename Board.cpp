#include "Board.h"


Board::Board(){
    board = 
"                                                           \n"
"        FP    KA  ??  IA  IA  BR  AA  VA  WW  MG    {}     \n"
"        NA                                          PA     \n"
"        TA                                          NC     \n"
"        CC                                          CC     \n"
"        SP                   5 C                    PA     \n"
"        PR                   ? 4                    SL     \n"
"        VA                                          ??     \n"
"        SA                                          PP     \n"
"        EC                                          LT     \n"
"        SP                                          BW     \n"
"        {}    CA  VA  ??  OA  RR  IT  BA  CC  MA    GO     \n"
"                                                           \n";

    detailedBoard =
"       ....  ....................................  ....    \n"
"        FP    KA  ??  IA  IA  BR  AA  VA  WW  MG    {}     \n"
"   .... NA                                          PA ....\n"
"   .... TA                                          NC ....\n"
"   .... CC                                          CC ....\n"
"   .... SP                   5 C                    PA ....\n"
"   .... PR                   ? 4                    SL ....\n"
"   .... VA                                          ?? ....\n"
"   .... SA                                          PP ....\n"
"   .... EC                                          LT ....\n"
"   .... SP                                          BW ....\n"
"        {}    CA  VA  ??  OA  RR  IT  BA  CC  MA    GO     \n"
"       ....  ....................................  ....    \n";
}

Board::Board(Tile** boardTile){
    
}

// Only pawn paths and dice values should change during play.
void Board::editBoard(char character, int index){
    board[index] = character;
    detailedBoard[index] = character;
}

std::string Board::getBoard(){
    return board;
}

std::string Board::getDetailedBoard(){
    return detailedBoard;
}

void Board::setBoard(std::string board){
    this->board = board;
}

void Board::setDetailedBoard(std::string detailedBoard){
    this->detailedBoard = detailedBoard;
}

void Board::printBoard(){
    std::cout << board << std::endl;
}

void Board::printDetailedBoard(){
    std::cout << detailedBoard << std::endl;
}


void Board::printDebugBoard(int version){
    switch (version){
        case 0:
            for (int i = 0; i < board.size(); i++){
                if (board[i] != '\n'){
                    std::cout << i << " ";
                } else {
                    std::cout << "\n";
                }
            }
        break;
        case 1:
            for (int i = 0; i < board.size(); i++){
                if (board[i] != '\n'){
                    std::cout << board[i] << ":" << i;
                } else {
                    std::cout << "\n";
                }
            }
        break;
        case 2:
            for (int i = 0; i < board.size(); i++){
                if (board[i] == '\n'){
                    std::cout << "\n";
                } else if (board[i] != ' '){
                    std::cout << board[i] << ":" << i << " ";
                }
            }
        break;
        case 3:
            for (int i = 0; i < detailedBoard.size(); i++){
                if (detailedBoard[i] == '\n'){
                    std::cout << "\n";
                } else if (detailedBoard[i] != ' '){
                    std::cout << detailedBoard[i] << ":" << i << " ";
                }
            }
        break;
    }
}

// Player Board Functions
void Board::initPlayersOnBoard(Player* players, int n){
    for (int i = 0; i < n; i++){
        playerLocations[players[i]] = 0;
        boardTiles[0]->enterPath(players[i].getPlayerPawn());
    }
}

int Board::returnPlayerLocation(const Player& player) const{
    auto it = playerLocations.find(player);
    if (it != playerLocations.end()){
        return (it->second%40);
    } else {
        return -1;
    }
}

void Board::stepForawrd(Player& player){
    auto it = playerLocations.find(player);
    if (it != playerLocations.end()){
        boardTiles[it->second%40]->exitPath(player.getPlayerPawn());
        it->second += 1;
        boardTiles[it->second%40]->enterPath(player.getPlayerPawn());
    } else {
        return; // player doesn't exist in the map / couldn't be found.
    }
}

void Board::moveForward(Player& player, int n){
    auto it = playerLocations.find(player);
    if (it != playerLocations.end()){
        boardTiles[it->second%40]->exitPath(player.getPlayerPawn());
        it->second += n;
        boardTiles[it->second%40]->enterPath(player.getPlayerPawn());
    } else {
        return; // player doesn't exist in the map / couldn't be found.
    }
}

void Board::stepBackward(Player& player){
    auto it = playerLocations.find(player);
    if (it != playerLocations.end()){
        boardTiles[it->second%40]->exitPath(player.getPlayerPawn());
        it->second -= 1;
        if (it->second < 0){it->second = 40 + it->second;}
        boardTiles[it->second]->enterPath(player.getPlayerPawn());
    } else {
        return; // player doesn't exist in the map / couldn't be found.
    }
}

void Board::moveBackward(Player& player, int n){
    auto it = playerLocations.find(player);
    if (it != playerLocations.end()){
        boardTiles[it->second%40]->exitPath(player.getPlayerPawn());
        it->second -= n;
        if (it->second < 0){it->second = 40 + it->second;}
        boardTiles[it->second]->enterPath(player.getPlayerPawn());
    } else {
        return; // player doesn't exist in the map / couldn't be found.
    }
}


Tile** Board::getBoardTiles(){
    return boardTiles;
}

void Board::setBoardTiles(Tile** boardTile){
    this->boardTiles = boardTile;
}
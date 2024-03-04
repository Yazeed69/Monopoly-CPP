#include "BoardMaster.h"


BoardMaster::BoardMaster(){
    bool valid = false;
    size = 0;
    fileName = "Default.txt";
    numOfDices = 2;
    dices = new Dice[numOfDices];
    valid = isFileValid(fileName, size);
    createBoard();
}

Board* BoardMaster::createBoard(){
    board = new Board;
    board->setBoardTiles(boardTiles);
    std::string boardStr = 
"       " + board->getBoardTiles()[20]->getPath()+ "  " + board->getBoardTiles()[21]->getPath()+ board->getBoardTiles()[22]->getPath()+ board->getBoardTiles()[23]->getPath()+ board->getBoardTiles()[24]->getPath()+ board->getBoardTiles()[25]->getPath()+ board->getBoardTiles()[26]->getPath()+ board->getBoardTiles()[27]->getPath()+ board->getBoardTiles()[28]->getPath()+ board->getBoardTiles()[29]->getPath()+ "  " + board->getBoardTiles()[30]->getPath()+ "    \n"+
"        " + board->getBoardTiles()[20]->getTileAbbreviation()+ "    " + board->getBoardTiles()[21]->getTileAbbreviation()+ "  " + board->getBoardTiles()[22]->getTileAbbreviation()+ "  " + board->getBoardTiles()[23]->getTileAbbreviation()+ "  " + board->getBoardTiles()[24]->getTileAbbreviation()+ "  " + board->getBoardTiles()[25]->getTileAbbreviation()+ "  " + board->getBoardTiles()[26]->getTileAbbreviation()+ "  " + board->getBoardTiles()[27]->getTileAbbreviation()+ "  " + board->getBoardTiles()[28]->getTileAbbreviation()+ "  " + board->getBoardTiles()[29]->getTileAbbreviation()+ "    " + board->getBoardTiles()[30]->getTileAbbreviation()+ "     \n"+
"   " + board->getBoardTiles()[19]->getPath()+ " " + board->getBoardTiles()[19]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[31]->getTileAbbreviation()+ " " + board->getBoardTiles()[31]->getPath()+ "\n"+
"   " + board->getBoardTiles()[18]->getPath()+ " " + board->getBoardTiles()[18]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[32]->getTileAbbreviation()+ " " + board->getBoardTiles()[32]->getPath()+ "\n"+
"   " + board->getBoardTiles()[17]->getPath()+ " " + board->getBoardTiles()[17]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[33]->getTileAbbreviation()+ " " + board->getBoardTiles()[33]->getPath()+ "\n"+
"   " + board->getBoardTiles()[16]->getPath()+ " " + board->getBoardTiles()[16]->getTileAbbreviation()+ "                   " + std::to_string(dices[0].getFaceUp()) + " " + "C                    " +board->getBoardTiles()[34]->getTileAbbreviation()+ " " + board->getBoardTiles()[34]->getPath()+ "\n"+
"   " + board->getBoardTiles()[15]->getPath()+ " " + board->getBoardTiles()[15]->getTileAbbreviation()+ "                   ?" + " " + std::to_string(dices[1].getFaceUp()) + "                    " +board->getBoardTiles()[35]->getTileAbbreviation()+ " " + board->getBoardTiles()[35]->getPath()+ "\n"+
"   " + board->getBoardTiles()[14]->getPath()+ " " + board->getBoardTiles()[14]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[36]->getTileAbbreviation()+ " " + board->getBoardTiles()[36]->getPath()+ "\n"+
"   " + board->getBoardTiles()[13]->getPath()+ " " + board->getBoardTiles()[13]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[37]->getTileAbbreviation()+ " " + board->getBoardTiles()[37]->getPath()+ "\n"+
"   " + board->getBoardTiles()[12]->getPath()+ " " + board->getBoardTiles()[12]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[38]->getTileAbbreviation()+ " " + board->getBoardTiles()[38]->getPath()+ "\n"+
"   " + board->getBoardTiles()[11]->getPath()+ " " + board->getBoardTiles()[11]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[39]->getTileAbbreviation()+ " " + board->getBoardTiles()[39]->getPath()+ "\n"+
"        " + board->getBoardTiles()[10]->getTileAbbreviation()+ "    " + board->getBoardTiles()[9]->getTileAbbreviation()+ "  " + board->getBoardTiles()[8]->getTileAbbreviation()+ "  " + board->getBoardTiles()[7]->getTileAbbreviation()+ "  " + board->getBoardTiles()[6]->getTileAbbreviation()+ "  " + board->getBoardTiles()[5]->getTileAbbreviation()+ "  " + board->getBoardTiles()[4]->getTileAbbreviation()+ "  " + board->getBoardTiles()[3]->getTileAbbreviation()+ "  " + board->getBoardTiles()[2]->getTileAbbreviation()+ "  " + board->getBoardTiles()[1]->getTileAbbreviation()+ "    " + board->getBoardTiles()[0]->getTileAbbreviation()+ "     \n"+
"       " + board->getBoardTiles()[10]->getPath()+ "  " + board->getBoardTiles()[9]->getPath()+ board->getBoardTiles()[8]->getPath()+ board->getBoardTiles()[7]->getPath()+ board->getBoardTiles()[6]->getPath()+ board->getBoardTiles()[5]->getPath()+ board->getBoardTiles()[4]->getPath()+ board->getBoardTiles()[3]->getPath()+ board->getBoardTiles()[2]->getPath()+ board->getBoardTiles()[1]->getPath()+ "  " + board->getBoardTiles()[0]->getPath()+ "    \n";
    
    std::string dboardStr = 
"       " + board->getBoardTiles()[20]->getDPath()+ "  " + board->getBoardTiles()[21]->getDPath()+ board->getBoardTiles()[22]->getDPath()+ board->getBoardTiles()[23]->getDPath()+ board->getBoardTiles()[24]->getDPath()+ board->getBoardTiles()[25]->getDPath()+ board->getBoardTiles()[26]->getDPath()+ board->getBoardTiles()[27]->getDPath()+ board->getBoardTiles()[28]->getDPath()+ board->getBoardTiles()[29]->getDPath()+ "  " + board->getBoardTiles()[30]->getDPath()+ "    \n"+
"        " + board->getBoardTiles()[20]->getTileAbbreviation()+ "    " + board->getBoardTiles()[21]->getTileAbbreviation()+ "  " + board->getBoardTiles()[22]->getTileAbbreviation()+ "  " + board->getBoardTiles()[23]->getTileAbbreviation()+ "  " + board->getBoardTiles()[24]->getTileAbbreviation()+ "  " + board->getBoardTiles()[25]->getTileAbbreviation()+ "  " + board->getBoardTiles()[26]->getTileAbbreviation()+ "  " + board->getBoardTiles()[27]->getTileAbbreviation()+ "  " + board->getBoardTiles()[28]->getTileAbbreviation()+ "  " + board->getBoardTiles()[29]->getTileAbbreviation()+ "    " + board->getBoardTiles()[30]->getTileAbbreviation()+ "     \n"+
"   " + board->getBoardTiles()[19]->getDPath()+ " " + board->getBoardTiles()[19]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[31]->getTileAbbreviation()+ " " + board->getBoardTiles()[31]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[18]->getDPath()+ " " + board->getBoardTiles()[18]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[32]->getTileAbbreviation()+ " " + board->getBoardTiles()[32]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[17]->getDPath()+ " " + board->getBoardTiles()[17]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[33]->getTileAbbreviation()+ " " + board->getBoardTiles()[33]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[16]->getDPath()+ " " + board->getBoardTiles()[16]->getTileAbbreviation()+ "                   " + std::to_string(dices[0].getFaceUp()) + " " + "C                    " +board->getBoardTiles()[34]->getTileAbbreviation()+ " " + board->getBoardTiles()[34]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[15]->getDPath()+ " " + board->getBoardTiles()[15]->getTileAbbreviation()+ "                   ?" + " " + std::to_string(dices[1].getFaceUp()) + "                    " +board->getBoardTiles()[35]->getTileAbbreviation()+ " " + board->getBoardTiles()[35]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[14]->getDPath()+ " " + board->getBoardTiles()[14]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[36]->getTileAbbreviation()+ " " + board->getBoardTiles()[36]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[13]->getDPath()+ " " + board->getBoardTiles()[13]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[37]->getTileAbbreviation()+ " " + board->getBoardTiles()[37]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[12]->getDPath()+ " " + board->getBoardTiles()[12]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[38]->getTileAbbreviation()+ " " + board->getBoardTiles()[38]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[11]->getDPath()+ " " + board->getBoardTiles()[11]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[39]->getTileAbbreviation()+ " " + board->getBoardTiles()[39]->getDPath()+ "\n"+
"        " + board->getBoardTiles()[10]->getTileAbbreviation()+ "    " + board->getBoardTiles()[9]->getTileAbbreviation()+ "  " + board->getBoardTiles()[8]->getTileAbbreviation()+ "  " + board->getBoardTiles()[7]->getTileAbbreviation()+ "  " + board->getBoardTiles()[6]->getTileAbbreviation()+ "  " + board->getBoardTiles()[5]->getTileAbbreviation()+ "  " + board->getBoardTiles()[4]->getTileAbbreviation()+ "  " + board->getBoardTiles()[3]->getTileAbbreviation()+ "  " + board->getBoardTiles()[2]->getTileAbbreviation()+ "  " + board->getBoardTiles()[1]->getTileAbbreviation()+ "    " + board->getBoardTiles()[0]->getTileAbbreviation()+ "     \n"+
"       " + board->getBoardTiles()[10]->getDPath()+ "  " + board->getBoardTiles()[9]->getDPath()+ board->getBoardTiles()[8]->getDPath()+ board->getBoardTiles()[7]->getDPath()+ board->getBoardTiles()[6]->getDPath()+ board->getBoardTiles()[5]->getDPath()+ board->getBoardTiles()[4]->getDPath()+ board->getBoardTiles()[3]->getDPath()+ board->getBoardTiles()[2]->getDPath()+ board->getBoardTiles()[1]->getDPath()+ "  " + board->getBoardTiles()[0]->getDPath()+ "    \n";

    board->setDetailedBoard(dboardStr);
    board->setBoard(boardStr);
    return board;
}

void BoardMaster::updateBoard(Board* board){
board->setBoardTiles(boardTiles);
    std::string boardStr = 
"       " + board->getBoardTiles()[20]->getPath()+ "  " + board->getBoardTiles()[21]->getPath()+ board->getBoardTiles()[22]->getPath()+ board->getBoardTiles()[23]->getPath()+ board->getBoardTiles()[24]->getPath()+ board->getBoardTiles()[25]->getPath()+ board->getBoardTiles()[26]->getPath()+ board->getBoardTiles()[27]->getPath()+ board->getBoardTiles()[28]->getPath()+ board->getBoardTiles()[29]->getPath()+ "  " + board->getBoardTiles()[30]->getPath()+ "    \n"+
"        " + board->getBoardTiles()[20]->getTileAbbreviation()+ "    " + board->getBoardTiles()[21]->getTileAbbreviation()+ "  " + board->getBoardTiles()[22]->getTileAbbreviation()+ "  " + board->getBoardTiles()[23]->getTileAbbreviation()+ "  " + board->getBoardTiles()[24]->getTileAbbreviation()+ "  " + board->getBoardTiles()[25]->getTileAbbreviation()+ "  " + board->getBoardTiles()[26]->getTileAbbreviation()+ "  " + board->getBoardTiles()[27]->getTileAbbreviation()+ "  " + board->getBoardTiles()[28]->getTileAbbreviation()+ "  " + board->getBoardTiles()[29]->getTileAbbreviation()+ "    " + board->getBoardTiles()[30]->getTileAbbreviation()+ "     \n"+
"   " + board->getBoardTiles()[19]->getPath()+ " " + board->getBoardTiles()[19]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[31]->getTileAbbreviation()+ " " + board->getBoardTiles()[31]->getPath()+ "\n"+
"   " + board->getBoardTiles()[18]->getPath()+ " " + board->getBoardTiles()[18]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[32]->getTileAbbreviation()+ " " + board->getBoardTiles()[32]->getPath()+ "\n"+
"   " + board->getBoardTiles()[17]->getPath()+ " " + board->getBoardTiles()[17]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[33]->getTileAbbreviation()+ " " + board->getBoardTiles()[33]->getPath()+ "\n"+
"   " + board->getBoardTiles()[16]->getPath()+ " " + board->getBoardTiles()[16]->getTileAbbreviation()+ "                   " + std::to_string(dices[0].getFaceUp()) + " " + "C                    " +board->getBoardTiles()[34]->getTileAbbreviation()+ " " + board->getBoardTiles()[34]->getPath()+ "\n"+
"   " + board->getBoardTiles()[15]->getPath()+ " " + board->getBoardTiles()[15]->getTileAbbreviation()+ "                   ?" + " " + std::to_string(dices[1].getFaceUp()) + "                    " +board->getBoardTiles()[35]->getTileAbbreviation()+ " " + board->getBoardTiles()[35]->getPath()+ "\n"+
"   " + board->getBoardTiles()[14]->getPath()+ " " + board->getBoardTiles()[14]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[36]->getTileAbbreviation()+ " " + board->getBoardTiles()[36]->getPath()+ "\n"+
"   " + board->getBoardTiles()[13]->getPath()+ " " + board->getBoardTiles()[13]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[37]->getTileAbbreviation()+ " " + board->getBoardTiles()[37]->getPath()+ "\n"+
"   " + board->getBoardTiles()[12]->getPath()+ " " + board->getBoardTiles()[12]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[38]->getTileAbbreviation()+ " " + board->getBoardTiles()[38]->getPath()+ "\n"+
"   " + board->getBoardTiles()[11]->getPath()+ " " + board->getBoardTiles()[11]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[39]->getTileAbbreviation()+ " " + board->getBoardTiles()[39]->getPath()+ "\n"+
"        " + board->getBoardTiles()[10]->getTileAbbreviation()+ "    " + board->getBoardTiles()[9]->getTileAbbreviation()+ "  " + board->getBoardTiles()[8]->getTileAbbreviation()+ "  " + board->getBoardTiles()[7]->getTileAbbreviation()+ "  " + board->getBoardTiles()[6]->getTileAbbreviation()+ "  " + board->getBoardTiles()[5]->getTileAbbreviation()+ "  " + board->getBoardTiles()[4]->getTileAbbreviation()+ "  " + board->getBoardTiles()[3]->getTileAbbreviation()+ "  " + board->getBoardTiles()[2]->getTileAbbreviation()+ "  " + board->getBoardTiles()[1]->getTileAbbreviation()+ "    " + board->getBoardTiles()[0]->getTileAbbreviation()+ "     \n"+
"       " + board->getBoardTiles()[10]->getPath()+ "  " + board->getBoardTiles()[9]->getPath()+ board->getBoardTiles()[8]->getPath()+ board->getBoardTiles()[7]->getPath()+ board->getBoardTiles()[6]->getPath()+ board->getBoardTiles()[5]->getPath()+ board->getBoardTiles()[4]->getPath()+ board->getBoardTiles()[3]->getPath()+ board->getBoardTiles()[2]->getPath()+ board->getBoardTiles()[1]->getPath()+ "  " + board->getBoardTiles()[0]->getPath()+ "    \n";
    
    std::string dboardStr = 
"       " + board->getBoardTiles()[20]->getDPath()+ "  " + board->getBoardTiles()[21]->getDPath()+ board->getBoardTiles()[22]->getDPath()+ board->getBoardTiles()[23]->getDPath()+ board->getBoardTiles()[24]->getDPath()+ board->getBoardTiles()[25]->getDPath()+ board->getBoardTiles()[26]->getDPath()+ board->getBoardTiles()[27]->getDPath()+ board->getBoardTiles()[28]->getDPath()+ board->getBoardTiles()[29]->getDPath()+ "  " + board->getBoardTiles()[30]->getDPath()+ "    \n"+
"        " + board->getBoardTiles()[20]->getTileAbbreviation()+ "    " + board->getBoardTiles()[21]->getTileAbbreviation()+ "  " + board->getBoardTiles()[22]->getTileAbbreviation()+ "  " + board->getBoardTiles()[23]->getTileAbbreviation()+ "  " + board->getBoardTiles()[24]->getTileAbbreviation()+ "  " + board->getBoardTiles()[25]->getTileAbbreviation()+ "  " + board->getBoardTiles()[26]->getTileAbbreviation()+ "  " + board->getBoardTiles()[27]->getTileAbbreviation()+ "  " + board->getBoardTiles()[28]->getTileAbbreviation()+ "  " + board->getBoardTiles()[29]->getTileAbbreviation()+ "    " + board->getBoardTiles()[30]->getTileAbbreviation()+ "     \n"+
"   " + board->getBoardTiles()[19]->getDPath()+ " " + board->getBoardTiles()[19]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[31]->getTileAbbreviation()+ " " + board->getBoardTiles()[31]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[18]->getDPath()+ " " + board->getBoardTiles()[18]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[32]->getTileAbbreviation()+ " " + board->getBoardTiles()[32]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[17]->getDPath()+ " " + board->getBoardTiles()[17]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[33]->getTileAbbreviation()+ " " + board->getBoardTiles()[33]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[16]->getDPath()+ " " + board->getBoardTiles()[16]->getTileAbbreviation()+ "                   " + std::to_string(dices[0].getFaceUp()) + " " + "C                    " +board->getBoardTiles()[34]->getTileAbbreviation()+ " " + board->getBoardTiles()[34]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[15]->getDPath()+ " " + board->getBoardTiles()[15]->getTileAbbreviation()+ "                   ?" + " " + std::to_string(dices[1].getFaceUp()) + "                    " +board->getBoardTiles()[35]->getTileAbbreviation()+ " " + board->getBoardTiles()[35]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[14]->getDPath()+ " " + board->getBoardTiles()[14]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[36]->getTileAbbreviation()+ " " + board->getBoardTiles()[36]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[13]->getDPath()+ " " + board->getBoardTiles()[13]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[37]->getTileAbbreviation()+ " " + board->getBoardTiles()[37]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[12]->getDPath()+ " " + board->getBoardTiles()[12]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[38]->getTileAbbreviation()+ " " + board->getBoardTiles()[38]->getDPath()+ "\n"+
"   " + board->getBoardTiles()[11]->getDPath()+ " " + board->getBoardTiles()[11]->getTileAbbreviation()+ "                                          " + board->getBoardTiles()[39]->getTileAbbreviation()+ " " + board->getBoardTiles()[39]->getDPath()+ "\n"+
"        " + board->getBoardTiles()[10]->getTileAbbreviation()+ "    " + board->getBoardTiles()[9]->getTileAbbreviation()+ "  " + board->getBoardTiles()[8]->getTileAbbreviation()+ "  " + board->getBoardTiles()[7]->getTileAbbreviation()+ "  " + board->getBoardTiles()[6]->getTileAbbreviation()+ "  " + board->getBoardTiles()[5]->getTileAbbreviation()+ "  " + board->getBoardTiles()[4]->getTileAbbreviation()+ "  " + board->getBoardTiles()[3]->getTileAbbreviation()+ "  " + board->getBoardTiles()[2]->getTileAbbreviation()+ "  " + board->getBoardTiles()[1]->getTileAbbreviation()+ "    " + board->getBoardTiles()[0]->getTileAbbreviation()+ "     \n"+
"       " + board->getBoardTiles()[10]->getDPath()+ "  " + board->getBoardTiles()[9]->getDPath()+ board->getBoardTiles()[8]->getDPath()+ board->getBoardTiles()[7]->getDPath()+ board->getBoardTiles()[6]->getDPath()+ board->getBoardTiles()[5]->getDPath()+ board->getBoardTiles()[4]->getDPath()+ board->getBoardTiles()[3]->getDPath()+ board->getBoardTiles()[2]->getDPath()+ board->getBoardTiles()[1]->getDPath()+ "  " + board->getBoardTiles()[0]->getDPath()+ "    \n";

    board->setDetailedBoard(dboardStr);
    board->setBoard(boardStr);
}

int BoardMaster::roll(){
    int r = 0;
    for (int i = 0; i < numOfDices; i++){
        dices[i].roll();
        r += dices[i].getFaceUp();
    }
    return r;
}

bool BoardMaster::isWithinLimit(char type, int count){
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


bool BoardMaster::isFileValid(std::string fileName, int &size){
    std::ifstream file(fileName);
    std::ifstream temp(fileName);
    int i = 0;
    if (file){
        std::string line;
        while (std::getline(temp, line)){
            i++;
        }
        size = i;
        boardTiles = new Tile*[size];
        int propertyTile = 0, railroadTile = 0, chestTile = 0, chanceTile = 0, utilityTile = 0, taxTile = 0, hybridTile = 0, freeTile = 0, jailTile = 0, goTile = 0;
        char type;
        std::string name, abbreviation;
        int i = 0;
        while (file >> type >> name >> abbreviation){
            switch (type){
                case 'p':{
                    std::string colorSet;
                    int price, aloneRent, monopolyRent, oneHouseRent, twoHousesRent, threeHousesRent, fourHousesRent, hotelRent, mortgage, houseCost, hotelCost;
                    file >> colorSet >> price >> aloneRent >> monopolyRent >> oneHouseRent >> twoHousesRent >> threeHousesRent >> fourHousesRent >> mortgage >> houseCost >> hotelCost;
                    std::string description;
                    std::getline(file >> std::ws, description);
                    if (!isWithinLimit('p', ++propertyTile)){std::cerr << "Too many Properties max is 22" << std::endl; return false;}
                    boardTiles[i++] = new PropertyTile(name, abbreviation, description);
                }
                break;
                case 'r':{
                    int price, mortgage;
                    file >> price >> mortgage;
                    if (!isWithinLimit('r', railroadTile++)){std::cerr << "Too many Railroads max is 4" << std::endl; return false;}
                    boardTiles[i++] = new RailroadTile(name, abbreviation);
                }
                break;
                case 'c':{
                    if (!isWithinLimit('c',chestTile++)){std::cerr << "Too many Chests max is 3" << std::endl; return false;}
                    boardTiles[i++] = new ChestTile(name, abbreviation);
                }
                break;
                case '?':{
                    if (!isWithinLimit('?', chanceTile++)){std::cerr << "Too many Chances max is 3" << std::endl; return false;}
                    boardTiles[i++] = new ChanceTile(name, abbreviation);
                }
                break;
                case 'u':{
                    int price, rent, mortgage;
                    file >> price >> rent >> mortgage;
                    if (!isWithinLimit('u', utilityTile++)){std::cerr << "Too many Utilities max is 2" << std::endl; return false;}
                    boardTiles[i++] = new UtilityTile(name, abbreviation);
                }
                break;
                case 't':{
                    if (!isWithinLimit('t', taxTile++)){std::cerr << "Too many Tax Tiles max is 2" << std::endl; return false;}
                    boardTiles[i++] = new TaxTile(name, abbreviation);
                }
                break;
                case 'h':{
                    if (!isWithinLimit('h', hybridTile++)){std::cerr << "Too many Hybrid (Jail & Free Tile) Tiles max is 1" << std::endl; return false;}
                    boardTiles[i++] = new HybridTile(name, abbreviation);
                }
                break;
                case 'f':{
                    if (!isWithinLimit('f', freeTile++)){std::cerr << "Too many Free Tiles max is 1" << std::endl; return false;}
                    boardTiles[i++] = new FreeTile(name, abbreviation);
                }
                break;
                case 'j':{
                    if (!isWithinLimit('j', jailTile++)){std::cerr << "Too many Jails max is 1" << std::endl; return false;}
                    boardTiles[i++] = new ToJailTile(name, abbreviation);
                }
                break;
                case 'g':{
                    if (!isWithinLimit('g', goTile++)){std::cerr << "Too many Go Tiles max is 1" << std::endl; return false;}
                    boardTiles[i++] = new GoTile(name, abbreviation);
                }
                break;
            }
        }
    } else {
        std::cerr << "File doesn't Exist" << std::endl;
    }
    return true;
}
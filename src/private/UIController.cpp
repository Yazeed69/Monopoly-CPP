#include "UIController.h"

#include "GameContext.h"

UIController::UIController(GameContext* context) {
    this->context = context;
}

void UIController::clear_console() {
    std::cout << "\033[2J\033[1;1H";
}

void UIController::print_board() {
    board << "       " << get_path(20) << "  " << get_path(21) << get_path(22) << get_path(23) << get_path(24) << get_path(25) << get_path(26) << get_path(27) << get_path(28) << get_path(29) << "  " << get_path(30) << "    \n"
          << "        " << get_abbreviation(20) << "    " << get_abbreviation(21) << "  " << get_abbreviation(22) << "  " << get_abbreviation(23) << "  " << get_abbreviation(24) << "  " << get_abbreviation(25) << "  " << get_abbreviation(26) << "  " << get_abbreviation(27) << "  " << get_abbreviation(28) << "  " << get_abbreviation(29) << "    " << get_abbreviation(30) << "     \t\t" << get_player_name(0) << "\n"
          << "   " << get_path(19) << " " << get_abbreviation(19) << " " << get_houses(19) << " " << get_houses(21) << "  " << "  " << "  " << get_houses(23) << "  " << get_houses(24) << "  " << "  " << "  " << get_houses(26) << "  " << get_houses(27) << "  " << "  " << "  " << get_houses(29) << " " << get_houses(31) << " " << get_abbreviation(31) << " " << get_path(31) << "\t\t" << get_player_assets(0) << "\n"
          << "   " << get_path(18) << " " << get_abbreviation(18) << " " << get_houses(18) << "                                    " << get_houses(32) << " " << get_abbreviation(32) << " " << get_path(32) << "\n"
          << "   " << get_path(17) << " " << get_abbreviation(17) << "                                          "  << get_abbreviation(33) << " " << get_path(33) << "\t\t" << get_player_name(1) << "\n"
          << "   " << get_path(16) << " " << get_abbreviation(16) << " " << get_houses(16) << "                 " << get_dice_roll(0) << " C                " << get_houses(34) << " " << get_abbreviation(34) << " " << get_path(34) << "\t\t" << get_player_assets(1) << "\n"
          << "   " << get_path(15) << " " << get_abbreviation(15) << "                  ? " << get_dice_roll(1) << "                   " << get_abbreviation(35) << " " << get_path(35) << "\n"
          << "   " << get_path(14) << " " << get_abbreviation(14) << " " << get_houses(14) << "                                       " << get_abbreviation(36) << " " << get_path(36) << "\t\t" << get_player_name(2) << "\n"
          << "   " << get_path(13) << " " << get_abbreviation(13) << " " << get_houses(13) << "                                    " << get_houses(37) << " " << get_abbreviation(37) << " " << get_path(37) << "\t\t" << get_player_assets(2) << "\n"
          << "   " << get_path(12) << " " << get_abbreviation(12) << "                                          "  << get_abbreviation(38) << " " << get_path(38) << "\n"
          << "   " << get_path(11) << " " << get_abbreviation(11) << " " << get_houses(11) << " " << get_houses(9) << " " << get_houses(8) << " " << "  " << " " << get_houses(6) << " " << "  " << " " << "  " << " " << get_houses(3) << " " << "  " << " " << get_houses(1) << " " << get_houses(39) << " " << get_abbreviation(39) << " " << get_path(39) << "\t\t" << get_player_name(3) << "\n"
          << "    " << get_abbreviation(10) << "    " << get_abbreviation(9) << "  " << get_abbreviation(8) << "  " << get_abbreviation(7) << "  " << get_abbreviation(6) << "  " << get_abbreviation(5) << "  " << get_abbreviation(4) << "  " << get_abbreviation(3) << "  " << get_abbreviation(2) << "  " << get_abbreviation(1) << "    " << get_abbreviation(0) <<  "     \t\t" << get_player_assets(3) << "\n"
          << "       " << get_path(10) << "  " << get_path(9) << get_path(8) << get_path(7) << get_path(6) << get_path(5) << get_path(4) << get_path(3) << get_path(2) << get_path(1) << "  " << get_path(0) << "    \n";
    
    std::cout << board.str();
}

std::string UIController::get_path(unsigned char i){
    return context->get_board()->get_tile(i)->get_path();
}

std::string UIController::get_houses(unsigned char i){
    return context->get_board()->get_tile(i)->get_desc();
}

std::string UIController::get_abbreviation(unsigned char i){
    return context->get_board()->get_tile(i)->get_abbreviation();
}

std::string UIController::get_player_name(unsigned char i){
    std::ostringstream oss;
    oss << context->get_players()[i]->get_name() << " (" << context->get_players()[i]->get_pawn() << ")";
    return oss.str();
}

std::string UIController::get_player_assets(unsigned char i){
    std::ostringstream oss;
    oss << "$" <<  context->get_players()[i]->get_balance() << "  " << context->get_players()[i]->assets_string();
    return oss.str();
}

std::string UIController::get_dice_roll(unsigned char i){
    std::ostringstream oss;
    oss << context->get_die(i)->get_rolled();
    return oss.str();
}

void UIController::prompt(std::string message, std::string options, unsigned char num_of_options){
    prompt_stream << message << std::endl << options << std::endl;
}

void UIController::reaction(std::string message){
    reaction_stream << message << std::endl;
}
#include "UIController.h"
#include "Board.h"


UIController::UIController(GameContext* context) {
    this->context = context;
}

void UIController::clear_console() {
    std::cout << "\033[2J\033[1;1H";
}

void UIController::print_board() {
    clear_console();
    std::cout << "      " << get_path(20) << "  " << get_path(21) << get_path(22) << get_path(23) << get_path(24) << get_path(25) << get_path(26) << get_path(27) << get_path(28) << get_path(29) << "  " << get_path(30) << "    \n"
          << "        " << get_abbreviation(20) << "    " << get_abbreviation(21) << "  " << get_abbreviation(22) << "  " << get_abbreviation(23) << "  " << get_abbreviation(24) << "  " << get_abbreviation(25) << "  " << get_abbreviation(26) << "  " << get_abbreviation(27) << "  " << get_abbreviation(28) << "  " << get_abbreviation(29) << "    " << get_abbreviation(30) << "     \t\t" << get_player_name(0) << "\n"
          << "   " << get_path(19) << " " << get_abbreviation(19) << " " << get_houses(19) << " " << get_houses(21) << "  " << "  " << "  " << get_houses(23) << "  " << get_houses(24) << "  " << "  " << "  " << get_houses(26) << "  " << get_houses(27) << "  " << "  " << "  " << get_houses(29) << " " << get_houses(31) << " " << get_abbreviation(31) << " " << get_path(31) << "\t\t" << get_player_assets(0) << "\n"
          << "   " << get_path(18) << " " << get_abbreviation(18) << " " << get_houses(18) << "                                    " << get_houses(32) << " " << get_abbreviation(32) << " " << get_path(32) << "\n"
          << "   " << get_path(17) << " " << get_abbreviation(17) << "                                          "  << get_abbreviation(33) << " " << get_path(33) << "\t\t" << get_player_name(1) << "\n"
          << "   " << get_path(16) << " " << get_abbreviation(16) << " " << get_houses(16) << "                 " << get_dice_roll(0) << " C                " << get_houses(34) << " " << get_abbreviation(34) << " " << get_path(34) << "\t\t" << get_player_assets(1) << "\n"
          << "   " << get_path(15) << " " << get_abbreviation(15) << "                  ? " << get_dice_roll(1) << "                     " << get_abbreviation(35) << " " << get_path(35) << "\n"
          << "   " << get_path(14) << " " << get_abbreviation(14) << " " << get_houses(14) << "                                       " << get_abbreviation(36) << " " << get_path(36) << "\t\t" << get_player_name(2) << "\n"
          << "   " << get_path(13) << " " << get_abbreviation(13) << " " << get_houses(13) << "                                    " << get_houses(37) << " " << get_abbreviation(37) << " " << get_path(37) << "\t\t" << get_player_assets(2) << "\n"
          << "   " << get_path(12) << " " << get_abbreviation(12) << "                                          "  << get_abbreviation(38) << " " << get_path(38) << "\n"
          << "   " << get_path(11) << " " << get_abbreviation(11) << " " << get_houses(11) << " " << get_houses(9) << "  " << get_houses(8) << "      " << get_houses(6) << "          " << get_houses(3) << "      " << get_houses(1) << " " << get_houses(39) << " " << get_abbreviation(39) << " " << get_path(39) << "\t\t" << get_player_name(3) << "\n"
          << "    " << get_abbreviation(10) << "    " << get_abbreviation(9) << "  " << get_abbreviation(8) << "  " << get_abbreviation(7) << "  " << get_abbreviation(6) << "  " << get_abbreviation(5) << "  " << get_abbreviation(4) << "  " << get_abbreviation(3) << "  " << get_abbreviation(2) << "  " << get_abbreviation(1) << "    " << get_abbreviation(0) <<  "     \t\t" << get_player_assets(3) << "\n"
          << "       " << get_path(10) << "  " << get_path(9) << get_path(8) << get_path(7) << get_path(6) << get_path(5) << get_path(4) << get_path(3) << get_path(2) << get_path(1) << "  " << get_path(0) << "    \n";
}

const std::string& UIController::get_path(unsigned int i) const {
    return context->get_board()->get_tile(i)->get_path();
}

const std::string& UIController::get_houses(unsigned int i) const {
    return dynamic_cast<Street*>(context->get_board()->get_tile(i))->get_houses();
}

const std::string& UIController::get_abbreviation(unsigned int i) const {
    return context->get_board()->get_tile(i)->get_abbreviation();
}

std::string UIController::get_player_name(unsigned int i) const {
    std::ostringstream oss;
    oss << context->get_players()[i]->get_name() << " (" << context->get_players()[i]->get_pawn() << ")";
    return oss.str();
}

std::string UIController::get_player_assets(unsigned int i) const {
    std::ostringstream oss;
    oss << "$" <<  context->get_players()[i]->get_balance() << "  " << context->get_players()[i]->assets_string();
    return oss.str();
}

std::string UIController::get_dice_roll(unsigned int i) const {
    std::ostringstream oss;
    oss << context->get_die(i)->get_rolled();
    return oss.str();
}

void UIController::process_turn(State& state, bool& manage_assets, bool& trade, bool& valid_option) {
    print_board();
    whose_turn();
    switch (state) {
        case State::NORMAL:
            prompt("What would you like to do?", {"Roll", "Manage Assets", "Trade"});
            break;
        case State::JAIL:
            prompt("You are in jail. What would you like to do?", {"Roll Double", "Pay $50", "Use Get Out of Jail Free Card"});
            break;
        case State::JAIL_LAST_ROUND:
            prompt("You are in jail. What would you like to do?", {"Pay $50", "Use Get Out of Jail Free Card"});
            break;
    }
}

void UIController::process_turn(Tile_State& state, Game_State& game_state) {
    print_board();
    whose_turn();
    if (game_state == Game_State::PASSED_GO_REWARD) {
        reaction("You passed go and collected $200.");
    } else if (game_state == Game_State::LANDED_ON_GO_REWARD) {
        reaction("You landed on go and collected $200.");
    }
    switch (state) {
        case Tile_State::UNOWNED:
            reaction("You landed on " + context->get_current_tile()->get_name());
            prompt("What would you like to do?", {"Buy", "Pass"});
            break;
        case Tile_State::OWN_PROPERTY:
            reaction("You landed on " + context->get_current_tile()->get_name() + ".\n" + "You own this property.\n");
            break;
        case Tile_State::OWNED_STREET:
            prompt("You landed on " + context->get_current_tile()->get_name() + ".\n" + dynamic_cast<Property*>(context->get_current_tile())->get_owner()->get_name() + " owns this property.\n" + "You owe $" + std::to_string(dynamic_cast<Street*>(context->get_current_tile())->get_rent()) + ".\nWhat would you like to do?", {"Pay Rent"});
            break;
        case Tile_State::OWNED_RAILROAD:
            prompt("You landed on " + context->get_current_tile()->get_name() + ".\n" + dynamic_cast<Property*>(context->get_current_tile())->get_owner()->get_name() + " owns this property.\n" + "You owe $" + std::to_string(dynamic_cast<Railroad*>(context->get_current_tile())->get_rent(dynamic_cast<Railroad*>(context->get_current_tile())->get_owner()->get_num_railroads())) + ".\nWhat would you like to do?", {"Pay Rent"});
            break;
        case Tile_State::OWNED_UTILITY:
            prompt("You landed on " + context->get_current_tile()->get_name() + ".\n" + dynamic_cast<Property*>(context->get_current_tile())->get_owner()->get_name() + " owns this property.\n" + "You owe $" + std::to_string(dynamic_cast<Utility*>(context->get_current_tile())->get_rent(dynamic_cast<Utility*>(context->get_current_tile())->get_owner()->get_num_utilities(), context->get_current_player()->get_roll())) + ".\nWhat would you like to do?", {"Pay Rent"});
            break;
        case Tile_State::MORTGAGED:
            prompt("You landed on " + context->get_current_tile()->get_name() + ".\n" + "This property is mortgaged.\nWhat would you like to do?", {"Pass"});
            break;
        case Tile_State::DRAW_CC:
            reaction("You landed on " + context->get_current_tile()->get_name() + ".\n" + "You drew a card.\n");
            break;
        case Tile_State::DRAW_CHANCE:
            reaction("You landed on " + context->get_current_tile()->get_name() + ".\n" + "You drew a card.\n");
            break;
        case Tile_State::TAX:
            prompt("You landed on " + context->get_current_tile()->get_name() + ".\n" + "You owe $" + std::to_string(dynamic_cast<Tax*>(context->get_current_tile())->get_tax()) + ".\nWhat would you like to do?", {"Pay Tax"});
            break;
        case Tile_State::FREE:
            reaction("You landed on " + context->get_current_tile()->get_name() + ".\n" + "You get to take a break.\n");
            break;
        case Tile_State::FREE_POT:
            // get all the money in the pot
            if (dynamic_cast<FreeParking*>(context->get_current_tile())->peek_pot() > 0) {
                reaction("You landed on " + context->get_current_tile()->get_name() + ".\n" + "You get $" + std::to_string(dynamic_cast<FreeParking*>(context->get_current_tile())->peek_pot()) + " from the pot.\n");
            } else {
                reaction("You landed on " + context->get_current_tile()->get_name() + ".\n" + "The pot is empty.\n");
            }
            break;
        case Tile_State::TO_JAIL:
            reaction("You landed on " + context->get_current_tile()->get_name() + ".\n" + "You are going to jail.\n");
            break;
    }
}

void UIController::process_turn(End_Turn_State& state) {
    print_board();
    whose_turn();
    switch (state) {
        case End_Turn_State::BOUGHT_PROPERTY:
            reaction("You bought " + context->get_current_tile()->get_name());
            break;
        case End_Turn_State::PASSED_ON_PROPERTY:
            reaction("You passed on " + context->get_current_tile()->get_name());
            break;
        case End_Turn_State::PAYED_RENT:
            reaction("You payed " + context->get_current_tile()->get_name() + " owner $" + std::to_string(context->get_current_player()->get_last_paid_rent()) + " for rent.");
            break;
        case End_Turn_State::PAYED_TAX:
            reaction("You payed $" + std::to_string(context->get_current_player()->get_last_tax_paid()) + " in taxes.");
            break;
        case End_Turn_State::FREE_POT:
            reaction("You collected the free parking pot.");
            break;
        case End_Turn_State::TO_JAIL:
            reaction("You are going to jail.");
            break;
        case End_Turn_State::BANKRUPT:
            reaction("You went bankrupt and are out of the game.");
            break;
    }
    reaction("Your turn is over. Press any key to continue.");
}

void UIController::process_card(std::string &card_text) {
    print_board();
    whose_turn();
    reaction("You drew a card.\n" + card_text);
    reaction("Press any key to continue.");
}

void UIController::process_manage_assets(Game_State& state, std::vector<std::string>& full_sets, std::vector<std::string>& prices) {
    print_board();
    whose_turn();
    std::vector<Street*> temp_assets;
    std::vector<std::string> all_assets;
    switch (state) {
        case Game_State::MANAGE_ASSETS:
            if (full_sets.size() == 0) {
                reaction("You do not have any full sets.");
            } else {
                for (std::string& set : full_sets) {
                    temp_assets = context->get_board()->get_color_set_assets(set);
                    for (Street* asset : temp_assets) {
                        all_assets.push_back(asset->get_name());
                        prices.push_back(std::to_string(asset->get_build_cost()));
                    }
                }
                prompt("You have full sets on these properties. Where would you like to build?", all_assets, prices);
            }
            full_sets = all_assets;
            break;
    }
}

void UIController::process_manage_assets(Game_State& state, Manage_Assets_State& manage_assets_state, unsigned int option, std::vector<std::string>& full_sets, std::vector<std::string>& prices) {
    print_board();
    whose_turn();
    switch (manage_assets_state) {
        case Manage_Assets_State::BUILD_SUCCESS:
            reaction("You successfully built on " + full_sets[option - 1]);
            break;
        case Manage_Assets_State::BUILD_FAIL_NO_MONEY:
            reaction("You do not have enough money to build on " + full_sets[option - 1]);
            break;
        case Manage_Assets_State::BUILD_FAIL_NOT_EQUAL_BUILDINGS:
            reaction("You must build an equal number of buildings on each property in a set.");
            break;
        case Manage_Assets_State::BUILD_FAIL_MAX_BUILDINGS:
            reaction("You cannot build more than 5 buildings on a property.");
            break;
        case Manage_Assets_State::NULL_STATE:
            state = Game_State::RESET_STATE;
            break;
    }
}

void UIController::whose_turn() {
    player_stream << "It is " << context->get_current_player()->get_name() << "'s turn." << std::endl;
    std::cout << player_stream.str();
    player_stream.str("");
    player_stream.clear();
}

void UIController::prompt(std::string message, std::vector<std::string> options) {
    prompt_stream << message << std::endl;
    unsigned int i = 1;
    for (std::string& option : options){
        prompt_stream << i++ << ". " << option << std::endl;
    }
    std::cout << prompt_stream.str();
    prompt_stream.str("");
    prompt_stream.clear();
}

void UIController::prompt(std::string message, std::vector<std::string> options, std::vector<std::string> prices) {
    prompt_stream << message << std::endl;
    unsigned int i = 1;
    for (std::string& option : options){
        prompt_stream << i++ << ". " << option << " $" << prices[i - 2] << std::endl;
    }
    std::cout << prompt_stream.str();
    prompt_stream.str("");
    prompt_stream.clear();
}

void UIController::prompt(std::string &message, std::vector<std::string> &options) {
    prompt_stream << message << std::endl;
    unsigned int i = 1;
    for (std::string& option : options){
        prompt_stream << i++ << ". " << option << std::endl;
    }
    std::cout << prompt_stream.str();
    prompt_stream.str("");
    prompt_stream.clear();
}

void UIController::reaction(std::string& message){
    reaction_stream << message << std::endl;
    std::cout << reaction_stream.str();
    reaction_stream.str("");
    reaction_stream.clear();
}

void UIController::reaction(std::string message){
    reaction_stream << message << std::endl;
    std::cout << reaction_stream.str();
    reaction_stream.str("");
    reaction_stream.clear();
}

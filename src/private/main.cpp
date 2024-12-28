#include "Game.h"
#include "UIController.h"




int main() {
    Game* game = new Game();
    game->get_context()->get_board();

    UIController* ui = new UIController(game->get_context());
    ui->print_board();

    return 0;
}
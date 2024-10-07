#include "Dice.h"


Dice::Dice() : faces(6), engine(std::chrono::system_clock::now().time_since_epoch().count()) {
    roll();
}

void Dice::roll(){
    // Generate a random number between 1 and faces (inclusive)
    std::uniform_int_distribution<int> uniform_dist(1, faces);
    this->rolled = uniform_dist(engine);
}

int Dice::get_rolled(){
    return rolled;
}
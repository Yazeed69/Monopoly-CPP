#include "Dice.h"


Dice::Dice(): faces(6){
    roll();
}

unsigned char Dice::get_rolled() const {
    return rolled;
}

void Dice::roll(){
    std::uniform_int_distribution<unsigned char> uniform_dist(1, faces);
    this->rolled = uniform_dist(engine);
}
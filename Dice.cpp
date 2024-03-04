#include "Dice.h"

Dice::Dice(){
    sides = 6;
    faceUp = 1;
}

int Dice::getFaceUp(){
    return faceUp;
}

int Dice::getSides(){
    return sides;
}

void Dice::setFaceUp(int faceUp){
    this->faceUp = faceUp;
}

void Dice::setSides(int sides){
    this->sides = sides;
}

void Dice::roll(){
    static std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
    static std::uniform_int_distribution<int> uni(1, sides); 
    this->setFaceUp(uni(rng));
}
#ifndef DICE_H
#define DICE_H

#include <random>
#include <ctime>

class Dice{
    public:
        Dice(); // default Die
        Dice(int); // custom Die with custom number of faces
        int getFaceUp();
        int getSides();
        void setFaceUp(int);
        void setSides(int);
        void roll();
    private:
        int faceUp; // face value
        int sides;
};

#endif
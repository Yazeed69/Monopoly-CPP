#ifndef DICE_H
#define DICE

#include <random>
#include <chrono>

class Dice {
    public:
        Dice();
        
        unsigned char get_rolled() const;
        void roll();

    private:
        unsigned char faces;
        unsigned char rolled;
        std::default_random_engine engine;
};

#endif
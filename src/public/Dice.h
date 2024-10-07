#ifndef DICE_H
#define DICE_H

#include <random>
#include <chrono>

class Dice{
    public:
        Dice();
        int get_rolled();
        void roll();
    private:
        int faces; // number of faces
        int rolled; // rolled value
        std::default_random_engine engine;
};

#endif
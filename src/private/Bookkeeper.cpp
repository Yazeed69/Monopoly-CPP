#include "Bookkeeper.h"


Bookkeeper::Bookkeeper() {
    max_properties = {
        {"Brown", 2},
        {"Light Blue", 3},
        {"Pink", 3},
        {"Orange", 3},
        {"Red", 3},
        {"Yellow", 3},
        {"Green", 3},
        {"Dark Blue", 2},
        {"Railroad", 4},
        {"Utility", 2}
    };
    properties = {
        {"Brown", 0},
        {"Light Blue", 0},
        {"Pink", 0},
        {"Orange", 0},
        {"Red", 0},
        {"Yellow", 0},
        {"Green", 0},
        {"Dark Blue", 0},
        {"Railroad", 0},
        {"Utility", 0}
    };
}

void Bookkeeper::add_property(std::string color) {
    properties[color]++;
}

void Bookkeeper::remove_property(std::string color) {
    properties[color]--;
}

std::vector<std::string> Bookkeeper::full_sets() const {
    std::vector<std::string> full_sets;
    for (auto& [color, count] : properties) {
        if (count == max_properties.at(color)) {
            full_sets.push_back(color);
        }
    }
    return full_sets;
}

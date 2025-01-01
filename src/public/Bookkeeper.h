#ifndef BOOKKEEPER_H
#define BOOKKEEPER_H

#include <unordered_map>
#include <vector>
#include <string>

class Bookkeeper {
    public:
        Bookkeeper();
        void add_property(std::string color);
        void remove_property(std::string color);
        // return all full sets
        std::vector<std::string> full_sets() const;
    private:
        std::unordered_map<std::string, int> max_properties;
        std::unordered_map<std::string, int> properties;
};

#endif
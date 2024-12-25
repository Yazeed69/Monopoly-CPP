#ifndef TILE_H
#define TILE_H

#include <string>

class Tile {
    public:
        Tile();
        std::string get_name() const;
        std::string get_abbreviation() const;
        std::string get_color_set() const;
        std::string get_desc() const;

        void set_name(const std::string name);
        void set_abbreviation(const std::string abbreviation);
        void set_color_set(const std::string color_set);
        void set_desc(const std::string desc);

        std::string get_path() const;

        void enter_path();
        void exit_path();

        virtual void Action() = 0;

    private:
        std::string name;
        std::string abbreviation;
        std::string color_set;
        std::string desc;
        
        std::string path;
};

#endif
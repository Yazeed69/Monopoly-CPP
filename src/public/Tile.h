#ifndef TILE_H
#define TILE_H

#include <string>

class Tile {
    public:
        Tile();
        Tile(const std::string name, const std::string abbreviation, const std::string desc);
        std::string get_name() const;
        std::string get_abbreviation() const;
        std::string get_desc() const;

        void set_name(const std::string name);
        void set_abbreviation(const std::string abbreviation);
        void set_desc(const std::string desc);

        std::string get_path() const;

        void enter_path(char pawn);
        void exit_path(char pawn);

        virtual void Action() = 0;

    private:
        std::string name;
        std::string abbreviation;
        std::string desc;
        std::string path;
};

#endif
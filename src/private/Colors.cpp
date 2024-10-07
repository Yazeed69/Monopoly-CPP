// Colors.cpp
#include "Colors.h"

std::unordered_map<std::string, std::string> colorMap = {
    {"BG", "\033[48;2;255;255;255m"},
    {"GO", "\033[38;2;162;14;14m"}, // Gold
    {"BROWN", "\033[38;2;119;60;0m"}, // Saddle Brown
    {"CC", "\033[38;2;0;174;236m"}, // White
    {"INCTAX", "\033[38;2;226;176;31m"}, // Red
    {"RR", "\033[38;2;39;34;36m"}, // Black
    {"LIGHTBLUE", "\033[38;2;13;173;238m"}, // Light Blue
    {"CH1", "\033[38;2;236;5;10m"},    
    {"HYBRID", "\033[38;2;234;156;2m"}, // Orange
    {"PINK", "\033[38;2;254;41;174m"}, // Hot Pink
    {"ELECTRIC", "\033[38;2;0;255;255m"}, // Cyan
    {"ORANGE", "\033[38;2;254;95;8m"}, // Orange
    {"FREE", "\033[38;2;0;255;0m"}, // Lime Green
    {"RED", "\033[38;2;254;0;0m"}, // Red
    {"CH2", "\033[38;2;141;213;246m"}, // White
    {"YELLOW", "\033[38;2;255;255;0m"}, // Yellow
    {"WATER", "\033[38;2;0;0;255m"}, // Blue
    {"JAIL", "\033[38;2;31;95;178m"}, // Gray
    {"GREEN", "\033[38;2;4;156;4m"}, // Green
    {"CH3", "\033[38;2;207;24;20m"},
    {"DARKBLUE", "\033[38;2;6;79;159m"}, // Dark Blue
    {"LUXTAX", "\033[38;2;255;215;0m"}, // Gold for Luxury Tax
    {"HOUSE", "\033[38;2;255;0;0m"}, // Red for houses
    {"HOTEL", "\033[38;2;0;128;0m"}, // Green for hotels
    {"END", "\033[0m"} // Reset to default
};

std::string getColorCode(const std::string& colorName) {
    auto it = colorMap.find(colorName);
    if (it != colorMap.end()) {
        return it->second;
    }
    return "\033[0m"; // Return default (reset) if not found
}

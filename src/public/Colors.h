#ifndef COLORS_H
#define COLORS_H

#include <string>
#include <unordered_map>

extern std::unordered_map<std::string, std::string> colorMap;

std::string getColorCode(const std::string& colorName);

#endif
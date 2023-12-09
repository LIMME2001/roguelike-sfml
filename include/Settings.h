#ifndef SETTINGS_H
#define SETTINGS_H

#include <unordered_map>
#include <string>

extern std::unordered_map<std::string, int> INT_SETTINGS;
extern std::unordered_map<std::string, float> FLOAT_SETTINGS;
extern std::unordered_map<std::string, std::string> STRING_SETTINGS;

void readSettingsFromFile(const std::string& filename);

#endif

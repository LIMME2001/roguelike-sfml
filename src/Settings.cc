#include "Settings.h"
#include <iostream>
#include <sstream>
#include <fstream>

std::unordered_map<std::string, int> INT_SETTINGS;
std::unordered_map<std::string, float> FLOAT_SETTINGS;
std::unordered_map<std::string, std::string> STRING_SETTINGS;


// Load INT_SETTINGS and FLOAT_SETTINGS with data
void readSettingsFromFile(const std::string& filename) {
	// Open file
	std::ifstream file(filename);
	if (file.is_open()) {

		// Get each line
		std::string line;
		while (std::getline(file, line))
		{
			// Check if we should ignore the line
			if (line.length() == 0 || line.at(0) == '#') continue;

			// If line is correct format, read into the settings variables.
			std::istringstream linestream(line);
			std::string var, key, val;
			if (std::getline(linestream, var, ',') &&
			        std::getline(linestream, key, ',') &&
			        std::getline(linestream, val, ','))
			{
				if (var == "int") INT_SETTINGS[key] = std::stoi(val);
				else if (var == "float") FLOAT_SETTINGS[key] = std::stof(val);
				else if (var == "string") STRING_SETTINGS[key] = val;
				else std::cerr << "Invalid variable type for key: " << key << std::endl;
			}
			else
			{
				std::cerr << "Invalid line format: " << line << std::endl;
			}
		}
		file.close();
	}
	else
	{
		std::cerr << "Unable to open file: " << filename << std::endl;
	}
}


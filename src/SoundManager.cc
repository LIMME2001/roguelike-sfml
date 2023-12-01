#include <SFML/Audio.hpp>
#include <string>
#include "SoundManager.h"
#include <map>

std::map<std::string, sf::SoundBuffer> SoundManager::resources {};
std::map<std::string, std::vector<sf::Sound>> SoundManager::sounds {};
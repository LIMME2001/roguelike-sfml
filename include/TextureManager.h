#ifndef TEXTUREMANAGER_H
#define TEXTUREMANAGER_H

#include <SFML/Graphics.hpp>
#include <string>
#include <map>
/*
Kod hämtad från TDDC76 Fö8.
Länk: https://gitlab.liu.se/chrho44/tddc76-sfml
Hanterar lagring av sfml::Texture som används för instansernas sprites.
*/
class TextureManager
{
	static std::map<std::string, sf::Texture> resources;
public:
	static sf::Texture& load(std::string const& file)
	{
		auto it { resources.find(file) };
		if (it == end(resources))
		{
			sf::Texture texture;
			texture.loadFromFile(file);
			it = resources.insert({file, texture}).first;
		}
		return it->second;
	}
};

#endif
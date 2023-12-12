#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <SFML/Audio.hpp>
#include <string>
#include <map>
#include <vector>

/*
Inspiriread av koden i TextureManager.h. Hanterar lagring och uppspelning av ljud.
*/
class SoundManager
{
	static std::map<std::string, sf::SoundBuffer> resources;
	static std::map<std::string,  std::vector<sf::Sound>> sounds;
public:
	static sf::SoundBuffer& load(std::string const& file)
	{
		auto it { resources.find(file) };
		if (it == end(resources))
		{
			sf::SoundBuffer buffer;
			buffer.loadFromFile(file);
			it = resources.insert({file, buffer}).first;
			std::vector<sf::Sound> sound_vec{};
			for (int i = 0; i < 10; ++i)
			{
				sf::Sound sound;
				sound.setBuffer(it->second);
				sound_vec.push_back(sound);
			}
			sounds.insert({file, sound_vec});
		}
		return it->second;
	}
	static void play(std::string const & file)
	{
		auto it { sounds.find(file) };
		if (it != end(sounds))
		{
			for (int i = 0; i < 10; ++i)
			{
				if (it->second.at(i).getStatus() != sf::SoundSource::Playing)
				{
					it->second.at(i).play();
					break;
				}
			}
		}
	}
};

#endif
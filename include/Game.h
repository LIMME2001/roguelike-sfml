#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include "State.h"
#include <stack>
#include <vector>
#include "Element.h"
#include <SFML/Audio.hpp>

class Game : public State
{
public:
	Game(sf::RenderWindow& window);
	~Game();
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void update() override;
	void render(sf::RenderWindow& window) override;
	bool check_spawn_enemy();
	void spawn_runner(Element* player_pointer);
	void spawn_shooter(Element* player_pointer);
private:
	bool running;
	bool game_over;
	sf::Font game_font;
	sf::Text game_text;
	sf::Text time_text;
	sf::Text xp_text;
	sf::Clock time;
	std::vector<Element*> elements;
	sf::Music game_music;
	sf::Sprite background;
};

#endif
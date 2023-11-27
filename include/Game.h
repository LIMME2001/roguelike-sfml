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
	Game();
	~Game();
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void update() override;
	void render(sf::RenderWindow& window) override;
	void spawn_runner();
	void spawn_shooter();
private:
	bool running;
	bool game_over;
	sf::Font game_font;
	sf::Text game_text;
	sf::Clock time;
	std::vector<Element*> elements;
	sf::Music game_music;
};

#endif
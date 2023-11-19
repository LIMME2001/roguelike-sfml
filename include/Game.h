#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include "State.h"
#include <stack>

class Game : public State
{
public:
	Game();
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void update() override;
	void render(sf::RenderWindow& window) override;
private:
	sf::Font game_font;
	sf::Text game_text;
};

#endif
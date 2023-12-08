#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <SFML/Graphics.hpp>
#include "State.h"

class Leaderboard : public State
{
public:
	Leaderboard();
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void render(sf::RenderWindow& window) override;
private:
	sf::Font leaderboard_font;
	sf::Text leaderboard_text[5];
	sf::Text title_text;
	sf::Text return_text;
	sf::RectangleShape button;

};

#endif
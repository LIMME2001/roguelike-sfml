#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include "State.h"

class Menu : public State
{
public:
	Menu();
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void render(sf::RenderWindow& window) override;
private:
	sf::Font menu_font;
	sf::Text menu_text;
};

#endif
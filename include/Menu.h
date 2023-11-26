#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include "State.h"

class Menu : public State
{
public:
	Menu(sf::RenderWindow& window);
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void render(sf::RenderWindow& window) override;
private:
	sf::Font menu_font;
	sf::Text menu_text[4];
	sf::RectangleShape button[2];
	sf::Sprite background;
};

#endif
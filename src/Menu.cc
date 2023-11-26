#include <SFML/Graphics.hpp>
#include <stack>
#include "Menu.h"
#include "Game.h"
#include <iostream>

Menu::Menu(): menu_font{}, menu_text{}, State()
{
	setup_text(menu_font, menu_text, sf::Color::Yellow, "Press enter to play!");
}

void Menu::handle(sf::Event & event, std::stack<State * > & states, sf::RenderWindow & window)
{
	// Close window: exit
	if (event.type == sf::Event::Closed)
		window.close();

	// Keyboard input
	if (event.type == sf::Event::KeyPressed)
	{
		// Enter pressed
		if (event.key.code == sf::Keyboard::Enter)
			states.push(new Game{});
	}
}

void Menu::render(sf::RenderWindow& window)
{
	// Clear screen
	window.clear();

	// TODO: Draw stuff
	window.draw(menu_text);

	// Update the window
	window.display();
}
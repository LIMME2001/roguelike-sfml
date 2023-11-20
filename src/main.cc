#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include "State.h"
#include "Menu.h"
#include "Game.h"

int main()
{
	// Create window and states
	sf::Vector2i centerWindow((sf::VideoMode::getDesktopMode().width / 2) - 960, (sf::VideoMode::getDesktopMode().height / 2) - 540);
	sf::RenderWindow window(sf::VideoMode(1920, 1080), "SFML window", sf::Style::Close);
	window.setPosition(centerWindow);
	window.setFramerateLimit(60);
	std::stack<State*> states;
	states.push(new Menu{});


	while (window.isOpen())
	{
		// Get current state
		State* current_state = states.top();

		// Process events
		sf::Event event;
		while (window.pollEvent(event))
		{
			current_state->handle(event, states, window);
		}

		// Update logic
		current_state->update();

		// Draw on screen
		current_state->render(window);
	}

	return 0;
}
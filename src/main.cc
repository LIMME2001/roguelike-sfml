#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include "State.h"
#include "Menu.h"
#include "Game.h"

int main()
{
	// Create window and states
	sf::RenderWindow window(sf::VideoMode(800, 600), "SFML window", sf::Style::Close);
	window.setFramerateLimit(60);
	std::stack<State*> states;
	states.push(new Menu{});

	// main loop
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

		if (current_state->is_removed()) {
			delete current_state;
			states.pop();
		}
	}
	return 0;
}
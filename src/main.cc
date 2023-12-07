#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include "State.h"
#include "Menu.h"
#include "Game.h"
#include "Settings.h"

int main()
{
	// Load settings
	readSettingsFromFile("settings.txt");

	// Fullscreen or window size from settings
	int style = INT_SETTINGS["fullscreen"] == 1 ? sf::Style::Fullscreen : sf::Style::Close;
	if (INT_SETTINGS["fullscreen"] == 1)
	{
		sf::VideoMode mode = sf::VideoMode::getDesktopMode();	
		INT_SETTINGS["window_width"] = mode.width;
		INT_SETTINGS["window_height"] = mode.height;
	}

	// Create window
	sf::RenderWindow window(sf::VideoMode(INT_SETTINGS["window_width"],INT_SETTINGS["window_height"]), "Banger Game", style);
	window.setFramerateLimit(INT_SETTINGS["framerate"]);
	
	// Create states and add window
	std::stack<State*> states;
	states.push(new Menu{window});	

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

	// Delete remaining states from memory
	while (!states.empty())
	{
		State* current_state{states.top()};
		delete current_state;
		states.pop();
	}


	return 0;
}
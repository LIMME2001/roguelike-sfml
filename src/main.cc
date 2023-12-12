#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <stack>
#include <random>
#include "State.h"
#include "Menu.h"
#include "Game.h"
#include "Settings.h"
#include <string>

void set_username();

int main()
{
	// Load settings
	readSettingsFromFile("savefile/settings.txt");

	// Username
	set_username();

	// Set the random seed
	if (INT_SETTINGS["set_random_seed"] == 0) srand(time(0));
	else srand(INT_SETTINGS["set_random_seed"]);

	// Fullscreen or window size from settings
	int style = INT_SETTINGS["fullscreen"] == 1 ? sf::Style::Fullscreen : sf::Style::Close;
	if (INT_SETTINGS["fullscreen"] == 1)
	{
		sf::VideoMode mode = sf::VideoMode::getDesktopMode();
		INT_SETTINGS["window_width"] = mode.width;
		INT_SETTINGS["window_height"] = mode.height;
	}

	// Create window
	sf::RenderWindow window(sf::VideoMode(INT_SETTINGS["window_width"], INT_SETTINGS["window_height"]), "Banger Game", style);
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
		current_state->update(window);

		// Draw on screen
		current_state->render(window);

		// Remove current state from stack if removed=true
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

/*
Set the user's name used for the leaderboard.
Username sits at the top of the leaderboard file.
Meaning that the first row is the current user and the rest
is scoring/leaderboard as usual.*/
void set_username()
{
	std::cout << "Type your Username and press Enter: ";
	std::string username;
	std::cin >> username;
	username.insert(0, 1, '#');

	std::vector<std::string> data;
	std::string line;
	std::fstream readfile;
	readfile.open ("savefile/score/leaderboard.txt");

	while (getline(readfile, line))
	{
		if (line.at(0) == '#')
			data.push_back({username});
		else if (line.length() == 0) {}
		else data.push_back(line);
	}
	readfile.close();
	std::ofstream output;
	output.open ("savefile/score/leaderboard.txt");
	for (long unsigned int i = 0; i < data.size(); ++i)
	{
		output << data[i] << "\n";
	}
	output.close();
}
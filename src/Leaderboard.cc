#include <SFML/Graphics.hpp>
#include <stack>
#include <cmath>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include "Settings.h"
#include "Leaderboard.h"
#include "TextureManager.h"

Leaderboard::Leaderboard(): State(), leaderboard_font{}, leaderboard_text{}
{
	// Load leaderboard
	std::fstream leaderboard_file("leaderboard.txt");
	std::string line;
	int index{0};
	while (getline(leaderboard_file, line))
	{
		std::string name, time;
		std::istringstream linestream(line);

		std::getline(linestream, name, ',');
		std::getline(linestream, time, ',');

		setup_text(font, leaderboard_text[index], sf::Color::White, name + ": " + time + "s", 50);
		index++;
		if (index == 5) break;
	}
	setup_text(font, return_text, sf::Color::White, "Menu", INT_SETTINGS["window_height"] / 8);
	setup_text(font, title_text, sf::Color::White, "Leaderboard", INT_SETTINGS["window_height"] / 8);
	title_text.setStyle(sf::Text::Underlined);

	for (int i = 0; i < 5; ++i)
	{
		update_text(leaderboard_text[i], leaderboard_text[i].getString(), "center", sf::Vector2f(INT_SETTINGS["window_width"] / 2, INT_SETTINGS["window_height"] / 2 + (i - 2) * 50));
	}
	update_text(return_text, return_text.getString(), "bottom", sf::Vector2f(INT_SETTINGS["window_width"] / 2, INT_SETTINGS["window_height"] - 100));
	update_text(title_text, title_text.getString(), "top", sf::Vector2f(INT_SETTINGS["window_width"] / 2, 100));

	button.setSize(sf::Vector2f(return_text.getGlobalBounds().width * 1.1f, return_text.getGlobalBounds().height * 1.3f));
	sf::FloatRect text_rect = button.getGlobalBounds();
	button.setOrigin(text_rect.width / 2.0f, text_rect.height / 2.0f);
	text_rect = return_text.getGlobalBounds();
	button.setPosition(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f);
	button.setOutlineColor(sf::Color::Yellow);
	button.setFillColor(sf::Color::Transparent);
	button.setOutlineThickness(10);
}

void Leaderboard::handle(sf::Event & event, std::stack<State * > & states, sf::RenderWindow & window)
{
	// Close window: exit
	if (event.type == sf::Event::Closed)
		window.close();

	// Keyboard input
	if (event.type == sf::Event::MouseButtonPressed)
	{
		sf::Vector2f mouse_pos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
		//Exit Pressed
		if (button.getGlobalBounds().contains(mouse_pos))
			removed = true;

	}
}

void Leaderboard::render(sf::RenderWindow& window)
{
	// Clear screen
	window.clear();

	// TODO: Draw stuff
	window.draw(leaderboard_text[0]);
	window.draw(leaderboard_text[1]);
	window.draw(leaderboard_text[2]);
	window.draw(leaderboard_text[3]);
	window.draw(leaderboard_text[4]);
	window.draw(return_text);
	window.draw(title_text);
	window.draw(button);


	// Update the window
	window.display();
}
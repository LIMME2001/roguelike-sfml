#include <SFML/Graphics.hpp>
#include <stack>
#include <cmath>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include "Menu.h"
#include "Game.h"
#include "TextureManager.h"
#include "Settings.h"

Menu::Menu(sf::RenderWindow& window): State(), menu_font{}, menu_text{}, show_scoreboard{0}
{
	//Adjust Window
	int width = INT_SETTINGS["window_width"];
	int height = INT_SETTINGS["window_height"];

	sf::Vector2i centerWindow((sf::VideoMode::getDesktopMode().width / 2) - width / 2, (sf::VideoMode::getDesktopMode().height / 2) - height / 2);
	window.setPosition(centerWindow);

	//Setup all text
	setup_menu_text(menu_font, menu_text[0], sf::Color(255,255,0,0), STRING_SETTINGS["game_name"], height / 5, "center", sf::Vector2f(width / 2.0f, height / 7.0f));
	sf::FloatRect text_rect = menu_text[0].getGlobalBounds();
	setup_menu_text(menu_font, menu_text[1], sf::Color(255,255,0,0), "Version " + STRING_SETTINGS["game_version"], height / 15, "topright", sf::Vector2f(text_rect.left + text_rect.width, text_rect.top + text_rect.height + height / 500));
	setup_menu_text(menu_font, menu_text[2], sf::Color(255,255,0,0), "Play Game", height / 8, "top", sf::Vector2f(width / 2.0f, menu_text[1].getGlobalBounds().top + menu_text[1].getGlobalBounds().height + height / 15));
	setup_menu_text(menu_font, menu_text[3], sf::Color(255,255,0,0), "Scoreboard", height / 8, "top", sf::Vector2f(width / 2.0f, menu_text[2].getGlobalBounds().top + menu_text[2].getGlobalBounds().height + height / 12));
	setup_menu_text(menu_font, menu_text[4], sf::Color(255,255,0,0), "Exit", height / 8, "top", sf::Vector2f(width / 2.0f, menu_text[3].getGlobalBounds().top + menu_text[3].getGlobalBounds().height + height / 12));

	//Setup all buttons
	sf::Vector2f button_size(menu_text[2].getGlobalBounds().width * 1.2f, menu_text[2].getGlobalBounds().height * 1.3f);
	//Play Game Button
	text_rect = menu_text[2].getGlobalBounds();
	add_button(button[0], button_size, "center", sf::Vector2f(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f), sf::Color(255,255,0,0), 10, sf::Color::Transparent);
	//Scoreboard Button
	text_rect = menu_text[3].getGlobalBounds();
	add_button(button[1], button_size, "center", sf::Vector2f(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f), sf::Color(255,255,0,0), 10, sf::Color::Transparent);
	//Exit Button
	text_rect = menu_text[4].getGlobalBounds();
	add_button(button[2], button_size, "center", sf::Vector2f(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f), sf::Color(255,255,0,0), 10, sf::Color::Transparent);

	//Setup Background
	background.setTexture(TextureManager::load(STRING_SETTINGS["menu_bg"]));
	background.setScale(width / background.getLocalBounds().width, height / background.getLocalBounds().height);

	//Setup the fade in animation
	//filter(sf::Vector2f(INT_SETTINGS["window_width"], INT_SETTINGS["window_height"]))
	//filter.setFillColor(sf::Color(0, 0, 0, 255));
}

void Menu::leaderboard(int width, int height)
{
	leaderboard_text.clear();
	leaderboard_button[0] = sf::RectangleShape();

	std::fstream leaderboard_file("savefile/score/leaderboard.txt");
	std::string line;

	for (int i = 0; i < INT_SETTINGS["number_of_scores"] + 2; ++i)
	{
		sf::Text text;
		leaderboard_text.push_back(text);
	}

	setup_menu_text(menu_font, leaderboard_text[0], sf::Color::Yellow, "Return to Menu", height / 8, "center", sf::Vector2f(width / 2.0f, height - height / 7.0f));
	setup_menu_text(menu_font, leaderboard_text[1], sf::Color::Yellow, "Leaderboard", height / 5, "center", sf::Vector2f(width / 2.0f, height / 7.0f));

	sf::FloatRect text_rect = leaderboard_text[0].getGlobalBounds();
	sf::Vector2f button_size(leaderboard_text[0].getGlobalBounds().width * 1.2f, leaderboard_text[0].getGlobalBounds().height * 1.3f);
	add_button(leaderboard_button[0], button_size, "center", sf::Vector2f(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f), sf::Color::Yellow, 10, sf::Color::Transparent);

	int index{2};
	while (getline(leaderboard_file, line))
	{
		std::string name, time;
		std::istringstream linestream(line);

		if (line.at(0) == '#') {}
		else
		{
			std::getline(linestream, name, ',');
			std::getline(linestream, time, ',');

			text_rect = leaderboard_text[index - 1].getGlobalBounds();
			sf::Vector2f pos(width / 2, text_rect.top + text_rect.height + height / 30.0f);
			setup_menu_text(menu_font, leaderboard_text[index], sf::Color::Yellow, name + ": " + time + "s", height / (4 + index * 2), "top", pos);
			index++;
			if (index == INT_SETTINGS["number_of_scores"] + 2) break;
		}
	}
}

//Used for animations
void Menu::update(sf::RenderWindow& window)
{
	// if(1000 < startup_time.getElapsedTime().asMilliseconds() && filter.getFillColor().a !=0)
	// {
	// 	sf::Color current_color = filter.getFillColor();
	// 	current_color.a = current_color.a - 3;
	// 	filter.setFillColor(current_color);
	// }

	if(1 < startup_time.getElapsedTime().asSeconds() && menu_text[0].getFillColor().a != 255)
	{
		sf::Color current_color = menu_text[0].getFillColor();
		current_color.a = current_color.a + 3;
		menu_text[0].setFillColor(current_color);
		menu_text[1].setFillColor(current_color);
	}


	if(3 < startup_time.getElapsedTime().asSeconds() && menu_text[3].getFillColor().a != 255)
	{
		sf::Color current_color_2 = menu_text[3].getFillColor();
		current_color_2.a = current_color_2.a + 3;
		for(int i{0}; i < 3; i++)
		{
			menu_text[i+2].setFillColor(current_color_2);
			button[i].setOutlineColor(current_color_2);
		}
	}
}

void Menu::handle(sf::Event & event, std::stack<State * > & states, sf::RenderWindow & window)
{
	// Close window: exit
	if (event.type == sf::Event::Closed)
		window.close();

	if (show_scoreboard == 0)
	{	// Keyboard input
		if (event.type == sf::Event::MouseButtonPressed)
		{
			sf::Vector2f mouse_pos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
			//Play Game pressed
			if (button[0].getGlobalBounds().contains(mouse_pos))
				states.push(new Game);
			//Scoreboard Pressed
			if (button[1].getGlobalBounds().contains(mouse_pos))
			{
				show_scoreboard = !show_scoreboard;
				leaderboard(INT_SETTINGS["window_width"], INT_SETTINGS["window_height"]);
			}
			//Exit Pressed
			if (button[2].getGlobalBounds().contains(mouse_pos))
				window.close();
		}
	}

	else
	{
		if (event.type == sf::Event::MouseButtonPressed)
		{
			sf::Vector2f mouse_pos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
			//Exit Pressed
			if (leaderboard_button[0].getGlobalBounds().contains(mouse_pos))
				show_scoreboard = !show_scoreboard;
		}
	}

}

void Menu::render(sf::RenderWindow& window)
{
	// Clear screen
	window.clear();
	window.draw(background);
	if (show_scoreboard == 0)
	{
		// Draw stuff
		for (sf::RectangleShape but : button)
		{
			window.draw(but);
		}
		for (sf::Text m_tex : menu_text)
		{
			window.draw(m_tex);
		}
	} else
	{
		for (sf::Text lead_t : leaderboard_text)
		{
			window.draw(lead_t);
		}
		for (sf::RectangleShape lead_b : leaderboard_button)
		{
			window.draw(lead_b);
		}
	}
	//window.draw(filter);

	// Update the window
	window.display();
}
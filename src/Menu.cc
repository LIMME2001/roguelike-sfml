#include <SFML/Graphics.hpp>
#include <stack>
#include "Menu.h"
#include "Game.h"
#include <cmath>
#include <iostream>
#include "TextureManager.h"
#include "Leaderboard.h"
#include "Settings.h"

Menu::Menu(sf::RenderWindow& window): State(), menu_font{}, menu_text{}, show_scoreboard{0}
{
	//Adjust Window
	int width = window.getSize().x;
	int height = window.getSize().y;

	sf::Vector2i centerWindow((sf::VideoMode::getDesktopMode().width / 2) - width / 2, (sf::VideoMode::getDesktopMode().height / 2) - height / 2);
	window.setPosition(centerWindow);
	
	//Setup all text
	setup_menu_text(menu_font, menu_text[0], sf::Color::Yellow, STRING_SETTINGS["game_name"], height/5, "center", sf::Vector2f(width/2.0f,height/7.0f));
	sf::FloatRect text_rect = menu_text[0].getGlobalBounds();
	setup_menu_text(menu_font, menu_text[1], sf::Color::Yellow, "Version " + STRING_SETTINGS["game_version"], height/15, "topright", sf::Vector2f(text_rect.left + text_rect.width, text_rect.top + text_rect.height + height/500));
	setup_menu_text(menu_font, menu_text[2], sf::Color::Yellow, "Play Game", height/8, "top", sf::Vector2f(width/2.0f,menu_text[1].getGlobalBounds().top + menu_text[1].getGlobalBounds().height + height/15));
	setup_menu_text(menu_font, menu_text[3], sf::Color::Yellow, "Scoreboard", height/8, "top", sf::Vector2f(width/2.0f,menu_text[2].getGlobalBounds().top + menu_text[2].getGlobalBounds().height + height/12));
	setup_menu_text(menu_font, menu_text[4], sf::Color::Yellow, "Exit", height/8, "top", sf::Vector2f(width/2.0f,menu_text[3].getGlobalBounds().top + menu_text[3].getGlobalBounds().height + height/12));

	//Setup all buttons
	sf::Vector2f button_size(menu_text[2].getGlobalBounds().width * 1.2f,menu_text[2].getGlobalBounds().height* 1.3f);
	//Play Game Button
	text_rect = menu_text[2].getGlobalBounds();
	add_button(button[0], button_size, "center", sf::Vector2f(text_rect.left + text_rect.width/2.0f,text_rect.top  + text_rect.height/2.0f), sf::Color::Yellow, 10);
	//Scoreboard Button
	text_rect = menu_text[3].getGlobalBounds();
	add_button(button[1], button_size, "center", sf::Vector2f(text_rect.left + text_rect.width/2.0f, text_rect.top  + text_rect.height/2.0f), sf::Color::Yellow, 10);
	//Exit Button
	text_rect = menu_text[4].getGlobalBounds();
	add_button(button[2], button_size, "center", sf::Vector2f(text_rect.left + text_rect.width/2.0f, text_rect.top  + text_rect.height/2.0f), sf::Color::Yellow, 10);

	//Setup Background
	background.setTexture(TextureManager::load("resources/images/background.jpg"));
    background.setScale(width / background.getLocalBounds().width, height / background.getLocalBounds().height);
}

void Menu::handle(sf::Event & event, std::stack<State * > & states, sf::RenderWindow & window)
{
	// Close window: exit
	if (event.type == sf::Event::Closed)
		window.close();

	// Keyboard input
	if (event.type == sf::Event::MouseButtonPressed)
	{
		sf::Vector2f mouse_pos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
		//Play Game pressed
		if (button[0].getGlobalBounds().contains(mouse_pos))
			states.push(new Game);
		
		//Scoreboard Pressed
		if (button[1].getGlobalBounds().contains(mouse_pos))
			states.push(new Leaderboard);
		//Exit Pressed
		if (button[2].getGlobalBounds().contains(mouse_pos))
			window.close();
	}
}

void Menu::render(sf::RenderWindow& window)
{
	// Clear screen
	window.clear();

	// Draw stuff
	window.draw(background);
	for (sf::RectangleShape but : button)
	{
		window.draw(but);
	}
	for (sf::Text m_tex : menu_text)
	{
		window.draw(m_tex);
	}

	// Update the window
	window.display();
}
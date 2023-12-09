#include <SFML/Graphics.hpp>
#include <stack>
#include "Menu.h"
#include "Game.h"
#include <cmath>
#include <iostream>
#include "TextureManager.h"
#include "Settings.h"

Menu::Menu(sf::RenderWindow& window): State(), menu_font{}, menu_text{}
{
	//Adjust Window
	int width = window.getSize().x;
	int height = window.getSize().y;

	sf::Vector2i centerWindow((sf::VideoMode::getDesktopMode().width / 2) - width / 2, (sf::VideoMode::getDesktopMode().height / 2) - height / 2);
	window.setPosition(centerWindow);

	setup_text(menu_font, menu_text[0], sf::Color::Yellow, STRING_SETTINGS["game_name"], height / 5);
	sf::FloatRect text_rect = menu_text[0].getLocalBounds();
	menu_text[0].setOrigin(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f);
	menu_text[0].setPosition(sf::Vector2f(width / 2.0f, height / 7.0f));

	setup_text(menu_font, menu_text[1], sf::Color::Yellow, "Version " + STRING_SETTINGS["game_version"], height / 15);
	text_rect = menu_text[1].getLocalBounds();
	menu_text[1].setOrigin(text_rect.left + text_rect.width, text_rect.top);
	text_rect = menu_text[0].getGlobalBounds();
	menu_text[1].setPosition(sf::Vector2f(text_rect.left + text_rect.width, text_rect.top + text_rect.height + height / 500));

	setup_text(menu_font, menu_text[2], sf::Color::Yellow, "Play Game", height / 8);
	text_rect = menu_text[2].getLocalBounds();
	menu_text[2].setOrigin(text_rect.left + text_rect.width / 2.0f, text_rect.top);
	menu_text[2].setPosition(sf::Vector2f(width / 2.0f, menu_text[1].getGlobalBounds().top + menu_text[1].getGlobalBounds().height + height / 15));

	button[0].setSize(sf::Vector2f(menu_text[2].getGlobalBounds().width * 1.2f,menu_text[2].getGlobalBounds().height* 1.3f));
	text_rect = button[0].getLocalBounds();
	button[0].setOrigin(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f);
	text_rect = menu_text[2].getGlobalBounds();
	button[0].setPosition(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f);
	button[0].setOutlineColor(sf::Color::Yellow);
	button[0].setFillColor(sf::Color::Transparent);
	button[0].setOutlineThickness(10);

	setup_text(menu_font, menu_text[3], sf::Color::Yellow, "Scoreboard", height/8);
    text_rect = menu_text[3].getLocalBounds();
	menu_text[3].setOrigin(text_rect.left + text_rect.width/2.0f,text_rect.top);
	menu_text[3].setPosition(sf::Vector2f(width/2.0f,button[0].getGlobalBounds().top + button[0].getGlobalBounds().height + height/15));

	button[1].setSize(sf::Vector2f(menu_text[2].getGlobalBounds().width * 1.2f,menu_text[2].getLocalBounds().height* 1.3f));
	text_rect = button[1].getLocalBounds();
	button[1].setOrigin(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f);
	text_rect = menu_text[3].getGlobalBounds();
	button[1].setPosition(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height / 2.0f);
	button[1].setOutlineColor(sf::Color::Yellow);
	button[1].setFillColor(sf::Color::Transparent);
	button[1].setOutlineThickness(10);

	setup_text(menu_font, menu_text[4], sf::Color::Yellow, "Exit", height/8);
    text_rect = menu_text[4].getLocalBounds();
	menu_text[4].setOrigin(text_rect.left + text_rect.width/2.0f,text_rect.top);
	menu_text[4].setPosition(sf::Vector2f(width/2.0f,button[1].getGlobalBounds().top + button[1].getGlobalBounds().height + height/15));

	button[2].setSize(sf::Vector2f(menu_text[2].getGlobalBounds().width * 1.2f,menu_text[2].getLocalBounds().height* 1.3f));
	text_rect = button[2].getLocalBounds();
	button[2].setOrigin(text_rect.left + text_rect.width/2.0f,text_rect.top  + text_rect.height/2.0f);
	text_rect = menu_text[4].getGlobalBounds();
	button[2].setPosition(text_rect.left + text_rect.width/2.0f,text_rect.top  + text_rect.height/2.0f);
	button[2].setOutlineColor(sf::Color::Yellow);
	button[2].setFillColor(sf::Color::Transparent);
	button[2].setOutlineThickness(10);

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

		//Exit Pressed
		if (button[1].getGlobalBounds().contains(mouse_pos))
			window.close();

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
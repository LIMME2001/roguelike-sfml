#include <SFML/Graphics.hpp>
#include "Game.h"
#include <chrono>
#include <vector>
#include <iostream>
#include <random>
#include "Element.h"
#include "Player.h"
#include "Projectile.h"

Game::Game(): game_font{}, game_text{}, elements{}
{
	elements.push_back(new Player());
	setup_text(game_font, game_text, sf::Color::Red, "This is the game state!");
}

void Game::spawn_runner() {
	// behöver balanseras
	int seconds;
	seconds = time.getElapsedTime().asSeconds();
	int randomNum = std::rand() % 1000;
	int chance = randomNum + seconds;
	if (chance > 1000) {
		// kör runner konstruktor
	}
}

void Game::handle(sf::Event& event, std::stack<State * > & states, sf::RenderWindow& window)
{
	// Vid vissa knapptryck, gå till specifikt objekts handle funktion
	if (event.type == sf::Event::Closed)
		window.close();

	if (event.type == sf::Event::KeyPressed)
	{
		switch (event.key.code) {
		case sf::Keyboard::W:
		case sf::Keyboard::A:
		case sf::Keyboard::S:
		case sf::Keyboard::D:
			//elements.front()->handle();
			break;
		}
	}

	if(event.type == sf::Event::MouseButtonPressed)
	{
		elements.push_back(new Projectile(elements.front()->get_pos(), static_cast<sf::Vector2f>(sf::Mouse::getPosition(window))));
		std::cout << elements.size() << std::endl;
	}

}

void Game::update()
{
	/* kör varje instans update funktion
	for (Element* element : elements) {
		element->update();
	}
	*/
	Game::spawn_runner();
	//Game::spawn_runner();

}

void Game::render(sf::RenderWindow& window)
{
	// Clear screen
	window.clear();

	// TODO: Draw stuff
	for (Element* element : elements) 
	{
		element->render(window);
	}


	// Update the window
	window.display();
}

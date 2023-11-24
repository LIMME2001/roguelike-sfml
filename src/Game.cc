#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <iostream>
#include "Game.h"
#include "Element.h"
#include "Player.h"
#include "Runner.h"
#include "Shooter.h"
#include "Obstacle.h"
#include "Projectile.h"

Game::Game(): game_font{}, game_text{}, elements{}
{
	// Spawn player
	elements.push_back(new Player());

	// Spawn obstacles
	elements.push_back(new Obstacle(0, 0));
	elements.push_back(new Obstacle(1, 0));
	elements.push_back(new Obstacle(2, 0));
	elements.push_back(new Obstacle(3, 0));
}

void Game::spawn_runner() {
	// Needs balancing
	int seconds;
	seconds = time.getElapsedTime().asSeconds();
	int randomNum = std::rand() % 1000;
	int chance = randomNum + seconds;
	if (chance > 1000) {
		elements.push_back(new Runner(1,1,1));
	}
}

void Game::spawn_shooter() {
	// Needs balancing
	int seconds;
	seconds = time.getElapsedTime().asSeconds();
	int randomNum = std::rand() % 1000;
	int chance = randomNum + seconds;
	if (chance > 1000) {
		elements.push_back(new Shooter(300,1,1));
	}
}

void Game::handle(sf::Event& event, std::stack<State * > & states, sf::RenderWindow& window)
{
	// Close window
	if (event.type == sf::Event::Closed)
		window.close();

	// TODO: Maybe run handle for each element and put this is player's handle?
	// Spawn new projectile
	if (event.type == sf::Event::MouseButtonPressed)
	{
		elements.push_back(new Projectile(elements.front()->get_pos(), static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)), true));
	}

	
}

void Game::update()
{
	//spawn_runner();
	spawn_shooter();

	// Update each element
	sf::Vector2f player_coords = elements.front()->get_pos();
	for (Element* element : elements)
	{
		//element->set_player_coords(player_coords);
		element->dir = element->calculate_direction(element->get_pos(),player_coords);
		element->update();
	}

	// TODO: Handle collisions
	for (unsigned i{0}; i < elements.size(); ++i)
	{
		for (unsigned j{i + 1}; j < elements.size(); ++j)
		{
			if (elements.at(i)->collides(elements.at(j)))
			{
				elements.at(i)->collision(elements.at(j));
				elements.at(j)->collision(elements.at(i));
			}
		}
	}

	for (unsigned i {0}; i < elements.size();) {

		if (elements.at(i) -> is_removed()) {

			std::swap(elements.at(i), elements.back());
			delete elements.back();
			elements.pop_back();
		}
		else {
			++i;
		}
	}
}

void Game::render(sf::RenderWindow& window)
{
	// Clear screen
	window.clear();

	// Draw elements
	for (Element* element : elements)
	{
		element->render(window);
	}

	// Update the window
	window.display();
}

#include <SFML/Graphics.hpp>
#include "Game.h"
#include <chrono>

#include <iostream> //ta bort, endast för testning


Game::Game(): game_font{}, game_text{}
{
	setup_text(game_font, game_text, sf::Color::Red, "This is the game state!");
}

void addElement(<Element> element) {
	elements.push_back(std::move(element));
}

void Game::handle(sf::Event& event, std::stack<State * > & states, sf::RenderWindow& window)
{
	// Close window: exit
	if (event.type == sf::Event::Closed)
		window.close();

	if (event.type == sf::Event::KeyPressed)
	{
		int dx;
		int dy;
		if (event.key.code == sf::Keyboard::W)
		{
			dx = 0;
			dy = -1;
		}
		if (event.key.code == sf::Keyboard::A)
		{
			dx = -1;
			dy = 0;
		}
		if (event.key.code == sf::Keyboard::S)
		{
			dx = 0;
			dy = 1;
		}
		if (event.key.code == sf::Keyboard::D)
		{
			dx = 1;
			dy = 0;
		}
		game_text.move(dx, dy);

	}
}

void Game::update()
{
	// uppdatera tiden
	std::chrono::high_resolution_clock::time_point currentTime{std::chrono::high_resolution_clock::now()};
	std::chrono::duration<double> elapsedSeconds = currentTime - startTime;
	std::cout << elapsedSeconds.count() << std::endl;


	//kör varje instans update funktion
	for (const auto& element : elements) {
		element->update();
	}





}

void Game::render(sf::RenderWindow& window)
{
	// Clear screen
	window.clear();

	// TODO: Draw stuff
	window.draw(game_text);

	// Update the window
	window.display();
}


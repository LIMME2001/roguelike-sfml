#include <SFML/Graphics.hpp>
#include "Game.h"

Game::Game(): game_font{}, game_text{}
{
	setup_text(game_font, game_text, sf::Color::Red, "This is the game state!");
}


void Game::handle(sf::Event& event, std::stack<State * > & states, sf::RenderWindow& window)
{
	// Close window: exit
	if (event.type == sf::Event::Closed)
		window.close();

	if (event.type == sf::Event::KeyPressed)
	{
		if (event.key.code == sf::Keyboard::Enter)
		{
			// Move text by random amount on Enter
			int dx = std::rand() % 20 - 10;
			int dy = std::rand() % 20 - 10;
			game_text.move(dx, dy);
		}
	}
}

void Game::update()
{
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
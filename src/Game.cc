#include <SFML/Graphics.hpp>
#include "Game.h"
#include <chrono>
#include <vector>
#include <iostream>


Game::Game(): game_font{}, game_text{}
{
	setup_text(game_font, game_text, sf::Color::Red, "This is the game state!");
}

void Game::spawn_runner() {
	int seconds;
	seconds = time.getElapsedTime().asSeconds();
	std::cout << seconds << std::endl;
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
	/*
    for (Element* element : elements) {
		element->render(window);
    }
	*/

	// Update the window
	window.display();
}

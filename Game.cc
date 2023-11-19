#include <SFML/Graphics.hpp>
#include "Game.h"
#include <chrono>
#include <vector>

Game::Game(): game_font{}, game_text{}
{
	setup_text(game_font, game_text, sf::Color::Red, "This is the game state!");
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
            player->handle();
            break;
	}
}

void Game::addElement(const Element& element) {
        elements.push_back(std::move(element));
	} 

void Game::update()
{
	// uppdatera tiden
	std::chrono::high_resolution_clock::time_point currentTime{std::chrono::high_resolution_clock::now()};
    std::chrono::duration<double> elapsedSeconds = currentTime - startTime;
	//std::cout << elapsedSeconds.count() << std::endl; printar ut tid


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
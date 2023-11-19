#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include "State.h"
#include <stack>
#include <chrono>
//#include "Element.h" lägg till efter element implementeras


//ersätt chrono med sprites implementation av time.

class Game : public State
{
public:
	Game();
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void update() override;
	void render(sf::RenderWindow& window) override;
	void addElement(const Element& element);
private:
	sf::Font game_font;
	sf::Text game_text;
	std::chrono::high_resolution_clock::time_point startTime{std::chrono::high_resolution_clock::now()};
	std::vector<Element> elements;  lägg till efter element implementeras



};

#endif
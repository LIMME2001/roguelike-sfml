#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include "State.h"
#include <stack>
//#include "Element.h" lägg till efter element implementeras

class Game : public State
{
public:
	Game();
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void update() override;
	void render(sf::RenderWindow& window) override;
	void spawn_runner();
private:
	sf::Font game_font;
	sf::Text game_text;
	sf::Clock time;
	std::vector<Element*> elements;
	//std::vector<Element> elements;  //lägg till efter element implementeras



};

#endif
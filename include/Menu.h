#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include "State.h"
#include "Settings.h"
#include <vector>

class Menu : public State
{
public:
	Menu(sf::RenderWindow& window);
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void render(sf::RenderWindow& window) override;
	void update(sf::RenderWindow& window) override;
private:
	void leaderboard(int width, int height);
	sf::Font menu_font;
	sf::Text menu_text[5];
	sf::RectangleShape button[3];
	sf::Sprite background;
	std::vector<sf::Text> leaderboard_text;
	//sf::Text leaderboard_text[INT_SETTINGS["number_of_scores"]+2];
	sf::RectangleShape leaderboard_button[1];
	bool show_scoreboard;
	//sf::RectangleShape filter;
	sf::Clock startup_time;
};

#endif
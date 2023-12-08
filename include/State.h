#ifndef STATE_H
#define STATE_H

#include <SFML/Graphics.hpp>
#include <stack>
#include <string>

class State
{
public:
	State();
	virtual ~State() = default;
	virtual void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) = 0;
	virtual void update();
	virtual void render(sf::RenderWindow& window) = 0;
	bool is_removed() const;
protected:
	bool removed;
	sf::Font font;
	void setup_text(sf::Font& font, sf::Text& text, const sf::Color color, const std::string& text_string, int char_size);
	void update_text(sf::Text& text, const std::string& text_string, const std::string& origin, sf::Vector2f pos);
};

#endif
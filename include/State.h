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
	virtual void update(sf::RenderWindow& window) = 0;
	virtual void render(sf::RenderWindow& window) = 0;
	bool is_removed() const;
protected:
	bool removed;
	sf::Font font;
	void setup_text(sf::Font& font, sf::Text& text, const sf::Color color, const std::string& text_string, int char_size);
	void setup_menu_text(sf::Font& font, sf::Text& text, const sf::Color color, const std::string& text_string, int char_size, const std::string& origin, const sf::Vector2f pos);
	void update_text(sf::Text& text, const std::string& text_string, const std::string& origin, sf::Vector2f pos);
	void add_button(sf::RectangleShape& button, const sf::Vector2f& size, const std::string& origin, const sf::Vector2f& pos, const sf::Color color, const int thickness, sf::Color fill);
	void update_button(sf::RectangleShape& button, const sf::Vector2f& size, const std::string& origin, sf::Vector2f pos);
};

#endif
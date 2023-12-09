#include <SFML/Graphics.hpp>
#include "State.h"
#include "Settings.h"
#include <string>

State::State(): removed{false} {}

void State::update() {}

bool State::is_removed() const
{
	return removed;
}

void State::setup_text(sf::Font& font, sf::Text& text, const sf::Color color, const std::string& text_string, int char_size)
{
	// Setup text
	if (!font.loadFromFile(STRING_SETTINGS["font"]))
		throw std::runtime_error("Couldn't load font from: " + STRING_SETTINGS["font"]);
	text.setFont(font);
	text.setString(text_string);
	text.setCharacterSize(char_size);
	text.setFillColor(color);
}

void State::update_text(sf::Text& text, const std::string& text_string, const std::string& origin, sf::Vector2f pos)
{
	text.setString(text_string);
	sf::FloatRect text_rect{text.getGlobalBounds()};

	if (origin == "topleft") text.setOrigin(sf::Vector2f(0, 0));
	else if (origin == "top") text.setOrigin(sf::Vector2f(text_rect.width / 2, 0));
	else if (origin == "topright") text.setOrigin(sf::Vector2f(text_rect.width, 0));
	else if (origin == "left") text.setOrigin(sf::Vector2f(0, text_rect.height / 2));
	else if (origin == "center") text.setOrigin(sf::Vector2f(text_rect.width / 2, text_rect.height / 2));
	else if (origin == "right") text.setOrigin(sf::Vector2f(text_rect.width, text_rect.height / 2));
	else if (origin == "bottomleft") text.setOrigin(sf::Vector2f(0, text_rect.height));
	else if (origin == "bottom") text.setOrigin(sf::Vector2f(text_rect.width / 2, text_rect.height));
	else if (origin == "bottomright") text.setOrigin(sf::Vector2f(text_rect.width / 2, text_rect.height));

	text.setPosition(pos);
}

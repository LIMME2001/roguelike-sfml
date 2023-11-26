#include "State.h"
#include <string>

State::State(): removed{false} {}

void State::update() {}

bool State::is_removed() const
{
	return removed;
}

void State::setup_text(sf::Font& font, sf::Text& text, const sf::Color color, const std::string& text_string)
{
	// Setup text
	if (!font.loadFromFile("resources/fonts/Arial.ttf"))
		throw std::runtime_error("Couldn't load font");
	text.setFont(font);
	text.setString(text_string);
	text.setCharacterSize(30);
	text.setFillColor(color);
	text.setPosition(200, 200);
}
#include "State.h"
#include <string>

void State::update() {}

void State::setup_text(sf::Font& font, sf::Text& text, const sf::Color color, const std::string& text_string)
{
	// Setup text
	if (!font.loadFromFile("resources/fonts/EvilEmpire.ttf"))
		throw std::runtime_error("Couldn't load font");
	text.setFont(font);
	text.setString(text_string);
	text.setCharacterSize(30);
	text.setFillColor(color);
	text.setPosition(200, 200);
}
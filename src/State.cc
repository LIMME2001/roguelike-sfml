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

void State::setup_menu_text(sf::Font& font, sf::Text& text, const sf::Color color, const std::string& text_string, int char_size, const std::string& origin, const sf::Vector2f pos)
{
	setup_text(font, text, color, text_string, char_size);
	text.setString(text_string);
	sf::FloatRect text_rect{text.getGlobalBounds()};

	if (origin == "topleft") text.setOrigin(sf::Vector2f(text_rect.left,text_rect.top));
	else if (origin == "top") text.setOrigin(sf::Vector2f(text_rect.left + text_rect.width/2.0f, text_rect.top));
	else if (origin == "topright") text.setOrigin(sf::Vector2f(text_rect.left + text_rect.width, text_rect.top));
	else if (origin == "left") text.setOrigin(sf::Vector2f(text_rect.left,text_rect.top + text_rect.height/2.0f));
	else if (origin == "center") text.setOrigin(sf::Vector2f(text_rect.left + text_rect.width/2.0f,text_rect.top + text_rect.height/2.0f));
	else if (origin == "right") text.setOrigin(sf::Vector2f(text_rect.left + text_rect.width,text_rect.top + text_rect.height/2.0f));
	else if (origin == "bottomleft") text.setOrigin(sf::Vector2f(text_rect.left,text_rect.top + text_rect.height));
	else if (origin == "bottom") text.setOrigin(sf::Vector2f(text_rect.left + text_rect.width/2.0f,text_rect.top + text_rect.height));
	else if (origin == "bottomright") text.setOrigin(sf::Vector2f(text_rect.left + text_rect.width,text_rect.top + text_rect.height));

	text.setPosition(pos);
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

void State::add_button(sf::RectangleShape& button, const sf::Vector2f& size, const std::string& origin, const sf::Vector2f& pos, const sf::Color color, const int thickness, sf::Color fill)
{
	button.setSize(size);

	sf::FloatRect button_rect{button.getGlobalBounds()};

	if (origin == "topleft") button.setOrigin(sf::Vector2f(button_rect.left,button_rect.top));
	else if (origin == "top") button.setOrigin(sf::Vector2f(button_rect.left + button_rect.width/2.0f, button_rect.top));
	else if (origin == "topright") button.setOrigin(sf::Vector2f(button_rect.left + button_rect.width, button_rect.top));
	else if (origin == "left") button.setOrigin(sf::Vector2f(button_rect.left,button_rect.top + button_rect.height/2.0f));
	else if (origin == "center") button.setOrigin(sf::Vector2f(button_rect.left + button_rect.width/2.0f,button_rect.top + button_rect.height/2.0f));
	else if (origin == "right") button.setOrigin(sf::Vector2f(button_rect.left + button_rect.width,button_rect.top + button_rect.height/2.0f));
	else if (origin == "bottomleft") button.setOrigin(sf::Vector2f(button_rect.left,button_rect.top + button_rect.height));
	else if (origin == "bottom") button.setOrigin(sf::Vector2f(button_rect.left + button_rect.width/2.0f,button_rect.top + button_rect.height));
	else if (origin == "bottomright") button.setOrigin(sf::Vector2f(button_rect.left + button_rect.width,button_rect.top + button_rect.height));

	button.setPosition(pos);
	button.setOutlineColor(sf::Color::Yellow);
	button.setFillColor(fill);
	button.setOutlineThickness(thickness);
}

void State::update_button(sf::RectangleShape& button, const sf::Vector2f& size, const std::string& origin, sf::Vector2f pos)
{
	button.setSize(size);
	sf::FloatRect button_rect{button.getGlobalBounds()};

	if (origin == "topleft") button.setOrigin(sf::Vector2f(0, 0));
	else if (origin == "top") button.setOrigin(sf::Vector2f(button_rect.width / 2, 0));
	else if (origin == "topright") button.setOrigin(sf::Vector2f(button_rect.width, 0));
	else if (origin == "left") button.setOrigin(sf::Vector2f(0, button_rect.height / 2));
	else if (origin == "center") button.setOrigin(sf::Vector2f(button_rect.width / 2, button_rect.height / 2));
	else if (origin == "right") button.setOrigin(sf::Vector2f(button_rect.width, button_rect.height / 2));
	else if (origin == "bottomleft") button.setOrigin(sf::Vector2f(0, button_rect.height));
	else if (origin == "bottom") button.setOrigin(sf::Vector2f(button_rect.width / 2, button_rect.height));
	else if (origin == "bottomright") button.setOrigin(sf::Vector2f(button_rect.width / 2, button_rect.height));

	button.setPosition(pos);
}
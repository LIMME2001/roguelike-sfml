#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <string>

class Player
{
private:
	sf::Vector2f pos;
	sf::Vector2f size;
	sf::RectangleShape rect;
public:
	Player(sf::Vector2f pos, sf::Vector2f size, sf::Color color):
		pos{pos}, size{size}
	{
		rect.setFillColor(color);
		rect.setSize(size);
		rect.setOrigin(size / 2.0f);
		rect.setPosition(pos);
	}

	void render(sf::RenderWindow& window) {window.draw(rect);}
};


int main()
{
	// Create window and states
	unsigned screen_width{sf::VideoMode::getDesktopMode().width};
	unsigned screen_height{sf::VideoMode::getDesktopMode().height};
	sf::RenderWindow window(sf::VideoMode(screen_width, screen_height), "SFML window", sf::Style::Fullscreen);
	//window.setFramerateLimit(60);

	sf::Clock clock;

	Player p1{sf::Vector2f{100, 100}, sf::Vector2f{50, 50}, sf::Color::Blue};
	Player p2{sf::Vector2f{300, 200}, sf::Vector2f{20, 70}, sf::Color::Green};

	// main loop
	while (window.isOpen())
	{
		// Process events
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
			}
		}

		// Update logic

		// Draw on screen
		window.clear();
		p1.render(window);
		p2.render(window);
		window.display();
	}

	return 0;
}
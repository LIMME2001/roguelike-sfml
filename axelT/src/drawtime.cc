#include <SFML/Graphics.hpp>
#include <string>

int main()
{
	// Window
	sf::RenderWindow window(sf::VideoMode(800, 600), "SFML window");
	window.setFramerateLimit(60);

	// Text stuff
	sf::Font font;
	sf::Text text;
	std::string FONT_DIR{"resources/fonts/"};
	font.loadFromFile(FONT_DIR + "RubikPixels-Regular.ttf");
	text.setFont(font);
	text.setCharacterSize(69);
	text.setFillColor(sf::Color::Blue);
	sf::Rect rect = text.getLocalBounds();
	text.setOrigin(rect.width / 2, rect.height / 2);
	text.setPosition(window.getSize().x / 2, window.getSize().y / 2);

	// Time stuff
	sf::Clock clock; // Starts the clock.


	while (window.isOpen())
	{
		// Event processing
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
			}
		}

		// Update text with time
		sf::Time time = clock.getElapsedTime();
		text.setString(std::to_string(time.asSeconds()) + "s");

		// Update text's position
		rect = text.getLocalBounds();
		text.setOrigin(rect.width / 2, rect.height / 2);
		text.setPosition(window.getSize().x / 2, window.getSize().y / 2);

		// Draw
		window.clear();
		window.draw(text);
		window.display();
	}

	return 0;
}
#include <SFML/Graphics.hpp>


int main()
{
	sf::RenderWindow window(sf::VideoMode(800, 600), "SFML window");

	window.setFramerateLimit(60);

	// Create object
	float radius{50.0f};
	sf::CircleShape player{radius};

	while (window.isOpen())
	{
		// Event processing
		sf::Event event;
		while (window.pollEvent(event))
		{

			if (event.type == sf::Event::Closed)
			{
				sf::Vector2 curr_pos = window.getPosition();
				window.setPosition(sf::Vector2i(curr_pos.x + (rand() % 100 - 50),
				                                curr_pos.y + (rand() % 100 - 50)));
			}
		}

		window.clear();

		window.draw(player);

		window.display();
	}

	return 0;
}
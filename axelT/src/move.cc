#include <SFML/Graphics.hpp>


int main()
{
	// Initialize random seed
	srand(time(NULL));

	// Window
	sf::RenderWindow window(sf::VideoMode(800, 600), "SFML window");
	window.setFramerateLimit(60);

	// Object random stats
	float radius[5] = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f};
	sf::Color colors[5] = {sf::Color::White, sf::Color::Red, sf::Color::Green, sf::Color::Blue, sf::Color::Yellow};
	float thickness[5] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};

	// Arrays for keyboard/input
	// Order is right, up, left, down
	float speed{rand() % 3 + 3.0f};
	sf::Vector2f vel[5] = {sf::Vector2(speed, 0.0f), sf::Vector2(0.0f, -speed), sf::Vector2(-speed, 0.0f), sf::Vector2(0.0f, speed)};
	sf::Keyboard::Key keys[5] = {sf::Keyboard::Right, sf::Keyboard::Up, sf::Keyboard::Left, sf::Keyboard::Down};

	// Object creation
	sf::CircleShape player{radius[rand() % 5]};
	player.setOrigin(player.getRadius(), player.getRadius());
	player.setFillColor(colors[rand() % 5]);
	player.setOutlineColor(colors[rand() % 5]);
	player.setOutlineThickness(thickness[rand() % 5]);
	player.setPosition(window.getSize().x / 2, window.getSize().y / 2);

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

		// Input and move
		for (unsigned int i = 0; i < 4; ++i)
		{
			if (sf::Keyboard::isKeyPressed(keys[i]))
			{
				player.move(vel[i]);
			}
		}

		// Draw
		window.clear();
		window.draw(player);
		window.display();
	}

	return 0;
}
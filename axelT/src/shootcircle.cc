#include <SFML/Graphics.hpp>
#include <cmath>

class Circle
{
private:
	sf::CircleShape circle;
	sf::Vector2f vel;
public:
	Circle(sf::Vector2i start_pos, sf::Vector2i end_pos)
	{
		// Calculate normalized velocity
		sf::Vector2i dir = end_pos - start_pos;
		float length = std::sqrt(std::pow(dir.x, 2) + std::pow(dir.y, 2));
		int speed{10};
		vel = sf::Vector2f(speed * dir.x / length, speed * dir.y / length);

		// Set circle settings
		circle.setRadius(15.0f);
		circle.setOrigin(circle.getRadius(), circle.getRadius());
		circle.setFillColor(sf::Color::Red);
		circle.setPosition(400, 300);
	}

	void move()
	{
		circle.move(vel);
	}

	void draw(sf::RenderWindow& window)
	{
		window.draw(circle);
	}
};

int main()
{
	// Initialize random seed
	srand(time(NULL));

	// Window
	sf::RenderWindow window(sf::VideoMode(800, 600), "SFML window");
	window.setFramerateLimit(60);

	// circle vector
	std::vector<Circle*> circles{};
	sf::Vector2i center{400, 300};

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

			if (event.type == sf::Event::MouseButtonPressed)
			{
				sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);
				circles.push_back(new Circle(center, mouse_pos));
			}
		}

		// Move circles
		for (Circle* circle : circles)
		{
			circle->move();
		}

		// Draw
		window.clear();
		for (Circle* circle : circles)
		{
			circle->draw(window);
		}
		window.display();
	}

	return 0;
}
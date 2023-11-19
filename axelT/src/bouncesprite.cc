#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include <vector>

class Circle
{
private:
	sf::Sprite circle;
	sf::Texture texture;
	sf::Vector2f vel;
	float width;
	float speed;
public:
	Circle(sf::Vector2i start_pos, sf::Vector2i end_pos)
	{
		// Calculate normalized velocity
		sf::Vector2i dir = end_pos - start_pos;
		float length = std::sqrt(std::pow(dir.x, 2) + std::pow(dir.y, 2));
		vel = sf::Vector2f(dir.x / length, dir.y / length);

		// Set circle settings
		width = 50.0f;
		speed = 500;
		texture.loadFromFile("resources/images/ball.png");
		circle.setTexture(texture);
		circle.setScale(width / circle.getTextureRect().width, width / circle.getTextureRect().height);
		circle.setOrigin(circle.getTextureRect().width / 2, circle.getTextureRect().height / 2);
		circle.setPosition(400, 300);
	}

	void move(float delta_t)
	{
		circle.move(vel * delta_t * speed);
		sf::Vector2f pos{circle.getPosition()};
		if (pos.x < width / 2)
		{
			circle.setPosition(width / 2, pos.y);
			vel.x *= -1;
		}
		if (pos.y < width / 2)
		{
			circle.setPosition(pos.x, width / 2);
			vel.y *= -1;
		}
		if (pos.x > (800 - width / 2))
		{
			circle.setPosition(800 - width / 2, pos.y);
			vel.x *= -1;
		}
		if (pos.y > (600 - width / 2))
		{
			circle.setPosition(pos.x, 600 - width / 2);
			vel.y *= -1;
		}
	}

	void draw(sf::RenderWindow& window)
	{
		window.draw(circle);
	}

	bool is_outside()
	{
		sf::Vector2f pos{circle.getPosition()};
		return (pos.x < -(width / 2) || pos.x > 800 + width / 2 || pos.y < -(width / 2) || pos.y > 600 + width / 2);
	}
};

int main()
{
	// Initialize random seed
	srand(time(NULL));

	// Window
	sf::RenderWindow window(sf::VideoMode(800, 600), "SFML window");
	//window.setFramerateLimit(60);

	// circle vector
	std::vector<Circle*> circles{};
	sf::Vector2i center{400, 300};

	// Clock
	sf::Clock clock;
	sf::Clock updateFps;
	sf::Font font;
	font.loadFromFile("resources/fonts/Roboto-Thin.ttf");
	sf::Text fps{"xx", font};
	fps.setCharacterSize(30);
	//fps.setFillColor(sf::Color);
	//fps.setOrigin();
	//fps.setPosition();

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
		float delta_t = clock.restart().asSeconds();
		for (Circle* circle : circles)
		{
			circle->move(delta_t);
		}

		// Remove circles outside
		for (auto it = circles.begin(); it < circles.end(); ++it)
		{
			if ((*it)->is_outside())
				circles.erase(it);
		}

		// Draw
		window.clear();
		for (Circle* circle : circles)
		{
			circle->draw(window);
		}
		if (updateFps.getElapsedTime().asSeconds() > 1)
		{
			fps.setString(std::to_string((int)(1 / delta_t)) + "fps");
			updateFps.restart();
		}
		window.draw(fps);
		window.display();
	}

	return 0;
}
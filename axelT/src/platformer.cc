#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <string>

class Dot
{
private:
	float x_pos;
	float y_pos;
	int speed;
	sf::CircleShape dot;
	int screen_width;
	int screen_height;

	void setupCircle() {
		dot.setRadius(20);
		dot.setOrigin(dot.getRadius(), dot.getRadius());
		dot.setFillColor(sf::Color::Red);
	}

	void move_rel_window(sf::RenderWindow& window) {
		sf::Vector2i pos = window.getPosition();
		dot.setPosition(x_pos - pos.x, y_pos - pos.y);
	}

public:
	Dot(float x, float y, int speed, int win_width, int win_height):
		x_pos{x}, y_pos{y}, speed{speed}, screen_width{win_width}, screen_height{win_height}
	{
		setupCircle();
	}

	void move(sf::Vector2i vel, float delta) {
		x_pos += vel.x * speed * delta;
		y_pos += vel.y * speed * delta;
		x_pos = (x_pos < dot.getRadius() ? dot.getRadius() : (x_pos > (screen_width - dot.getRadius()) ? (screen_width - dot.getRadius()) : x_pos));
		y_pos = (y_pos < dot.getRadius() ? dot.getRadius() : (y_pos > (screen_height - dot.getRadius()) ? (screen_height - dot.getRadius()) : y_pos));
	}

	void render(sf::RenderWindow& window) {
		move_rel_window(window);
		window.draw(dot);
	}
};

int main()
{
	// Create window and states
	int window_width{600};
	int window_height{400};
	sf::RenderWindow window(sf::VideoMode(window_width, window_height), "SFML window", sf::Style::None);
	//window.setFramerateLimit(60);

	int screen_width{sf::VideoMode::getDesktopMode().width};
	int screen_height{sf::VideoMode::getDesktopMode().height};

	sf::Clock clock;
	Dot dot{20, 20, 200, screen_width, screen_height};


	// int x{ -10};
	// int y{1};
	// int z{10};
	// // Omit std::endl and it doesn't print (stays in buffer)
	// std::cout << (x < 0 ? 0 : (x > 5 ? 5 : x)) << std::endl;
	// std::cout << (y < 0 ? 0 : (y > 5 ? 5 : y)) << std::endl;
	// std::cout << (z < 0 ? 0 : (z > 5 ? 5 : z)) << std::endl;

	float window_x{200};
	float window_y{200};
	float window_speed{200};
	// main loop
	while (window.isOpen())
	{
		// Process events
		sf::Event event;
		while (window.pollEvent(event))
		{
		}

		// Update logic
		sf::Time delta = clock.restart();
		sf::Vector2i vel[5] = {sf::Vector2(1, 0), sf::Vector2(0, -1), sf::Vector2(-1, 0), sf::Vector2(0, 1)};
		sf::Keyboard::Key keys[5] = {sf::Keyboard::Right, sf::Keyboard::Up, sf::Keyboard::Left, sf::Keyboard::Down};
		for (unsigned int i = 0; i < 4; ++i)
		{
			if (sf::Keyboard::isKeyPressed(keys[i]))
			{
				dot.move(vel[i], delta.asSeconds());
			}
		}

		sf::Keyboard::Key wasd[5] = {sf::Keyboard::D, sf::Keyboard::W, sf::Keyboard::A, sf::Keyboard::S};
		for (unsigned int i = 0; i < 4; ++i)
		{
			if (sf::Keyboard::isKeyPressed(wasd[i]))
			{
				window_x += vel[i].x * window_speed * delta.asSeconds();
				window_y += vel[i].y * window_speed * delta.asSeconds();
			}
		}

		window_x = (window_x < 0 ? 0 : (window_x > (screen_width - window_width) ? (screen_width - window_width) : window_x));
		window_y = (window_y < 0 ? 0 : (window_y > (screen_height - window_height) ? (screen_height - window_height) : window_y));
		window.setPosition(sf::Vector2i{window_x, window_y});
		//sf::Vector2i pos = window.getPosition();
		//std::cout << "(" << std::to_string(pos.x) << "," << std::to_string(pos.y) << ")" << std::endl;
		// Draw on screen
		window.clear();
		dot.render(window);
		window.display();
	}

	return 0;
}
#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

class Platform;


class Platform
{
private:
	sf::Vector2f pos;
	sf::Vector2f size;
	sf::RectangleShape sprite;
public:
	Platform(sf::Vector2f start_pos, sf::Vector2f size): pos{start_pos}, size{size}
	{
		sprite.setFillColor(sf::Color::Blue);
		sprite.setSize(size);
		sprite.setOrigin(size / 2.0f);
		sprite.setPosition(pos);
	}

	void update(float highscore) {
		sprite.setPosition(pos + sf::Vector2f(0, highscore));
	}

	void render(sf::RenderWindow& window) {window.draw(sprite);}

	sf::FloatRect bounds() {return sprite.getGlobalBounds();}
};

class Player
{
private:
	sf::Vector2f pos;
	sf::Vector2f vel;
	sf::Vector2f acc;
	float speed;
	float highscore;
	sf::RectangleShape sprite;
public:
	Player(sf::Vector2f start_pos, sf::Vector2f size, float speed): pos{start_pos}, vel{}, acc{sf::Vector2f(0, 1.0f)}, speed{speed}, highscore{0}
	{
		sprite.setFillColor(sf::Color::White);
		sprite.setSize(size);
		sprite.setOrigin(sf::Vector2f(size.x / 2, size.y));
	}
	void handle(sf::Event& event)
	{
		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == 73)
			{	if (vel.y == 0)
				{
					vel.y = -0.3;
				}
			}
			if (event.key.code == 0)
			{
				std::cout << highscore << std::endl;
			}
		}
	}
	void update(float delta_t) {
		// Gravity
		vel += acc * delta_t;
		pos += vel;

		// Input
		sf::Vector2f dir[2] = {sf::Vector2f(speed, 0), sf::Vector2f(-speed, 0)};
		sf::Keyboard::Key keys[2] = {sf::Keyboard::Right, sf::Keyboard::Left};
		for (unsigned int i = 0; i < 2; ++i)
		{
			if (sf::Keyboard::isKeyPressed(keys[i]))
			{
				pos += dir[i] * delta_t;
			}
		}

		highscore = std::max(highscore, 450 - pos.y);
		// Update pos
		sprite.setPosition(pos);

	}
	void render(sf::RenderWindow& window) {window.draw(sprite);}

	bool check_collsion(Platform* p)
	{
		return bounds().intersects(p->bounds());
	}

	void handle_collision(Platform* p) {
		if (vel.y > 0)
		{
			vel.y = 0;
			pos.y = p->bounds().top;
		}
	}

	float get_highscore() {return highscore;}

	sf::FloatRect bounds() {return sprite.getGlobalBounds();}
};


int main()
{
	// Create window and states
	int win_width{300};
	int win_height{700};
	sf::RenderWindow window(sf::VideoMode(win_width, win_height), "Jumper", sf::Style::Close);
	//window.setFramerateLimit(60);

	sf::Clock clock;
	sf::Vector2f player_pos(win_width / 2, 470);
	sf::Vector2f player_size(10, 20);
	float player_speed{300};
	Player* player = new Player{player_pos, player_size, player_speed};

	// Platforms
	sf::Vector2f plat_pos(win_width / 2, 500);
	sf::Vector2f plat_size(150, 5);
	std::vector<Platform*> platforms;
	platforms.push_back(new Platform{plat_pos, plat_size});
	for (int i = 1; i < 10; ++i)
	{
		platforms.push_back(new Platform{plat_pos + sf::Vector2f(rand() % 200 - 100, -75 * i), plat_size});
	}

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

			player->handle(event);
		}

		// Update logic
		sf::Time delta = clock.restart();
		player->update(delta.asSeconds());
		for (Platform* p : platforms)
		{
			p->update(player->get_highscore());
		}

		// Collisions
		for (Platform* p : platforms)
		{
			if (player->check_collsion(p))
			{
				player->handle_collision(p);
			}
		}



		// Draw on screen
		window.clear();
		for (Platform* p : platforms)
		{
			p->render(window);
		}
		player->render(window);

		window.display();
	}

	return 0;
}
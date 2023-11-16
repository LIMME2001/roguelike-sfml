#ifndef DYNAMIC_H
#define DYNAMIC_H

#include <SFML/Graphics.hpp>
#include "Element.h"

class Dynamic : public Element
{
public:
	Dynamic(float x_pos, float y_pos, const sf::Texture& texture,
	        int speed, int health);
	void update(); // Move to Elements instead
protected:
	int speed;
	int health;

	void move(const sf::Vector2& vel);
	void shoot_projectile(const sf::Vector2& pos, const sf::Vector2& vel) const;
	sf::Vector2 calculate_direction(sf::Vector2 start_pos, sf::Vector2 end_pos) const;
	void update_health(int d_hp);
	int get_health() const;
	bool is_removed() const;
};

#endif
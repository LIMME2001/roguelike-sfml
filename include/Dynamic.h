#ifndef DYNAMIC_H
#define DYNAMIC_H

#include <SFML/Graphics.hpp>
#include "Element.h"

class Dynamic : public Element
{
public:
	Dynamic(int hp = 1);
protected:
	int speed;
	int health;

	void move(const sf::Vector2f& vel);
	void shoot_projectile(const sf::Vector2f& pos, const sf::Vector2f& vel) const;
	sf::Vector2f calculate_direction(sf::Vector2f start_pos, sf::Vector2f end_pos) const override;
	// TODO: Move to each child class
	virtual void collision(Element* const other) override;
	void update_health(int d_hp);
	int get_health() const;

};

#endif
#ifndef DYNAMIC_H
#define DYNAMIC_H

#include <SFML/Graphics.hpp>
#include "Element.h"

class Dynamic : public Element
{
public:
	Dynamic(sf::Vector2f spawn_pos, int hp = 3);
protected:
	int speed;
	int health;

	void move(const sf::Vector2f& vel);
	void shoot_projectile(const sf::Vector2f& pos, const sf::Vector2f& vel) const;
	sf::Vector2f calculate_direction(sf::Vector2f start_pos, sf::Vector2f end_pos) const override;
	virtual bool check_distance();
	// TODO: Move to each child class
	virtual void collision(Element* const other) override;
	void update_health(int d_hp);
	int get_health() const;


};

#endif
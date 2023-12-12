#ifndef DYNAMIC_H
#define DYNAMIC_H

#include <SFML/Graphics.hpp>
#include "Element.h"

class Dynamic : public Element
{
public:
	Dynamic(sf::Vector2f spawn_pos, int hp, float speed);

protected:
	int health;
	float speed;

	sf::Clock damage_clock; // Makes sure entity can't take damage every frame
	float damage_frequency;

	void move(const sf::Vector2f& vel);

	virtual bool check_distance();
	void update_health(int d_hp);
	int get_health() const;

};

#endif
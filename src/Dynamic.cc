#include "Dynamic.h"

Dynamic::Dynamic(float x_pos, float y_pos, const sf::Texture& texture,
                 int speed, int health): speed{speed}, health{health}
{}
	//Element(x_pos, y_pos, texture)


// Maybe move to Element instead
void Dynamic::update()
{}

void Dynamic::move(const sf::Vector2f& vel)
{}

void Dynamic::shoot_projectile(const sf::Vector2f& pos, const sf::Vector2f& vel) const
{}

sf::Vector2f Dynamic::calculate_direction(sf::Vector2f start_pos, sf::Vector2f end_pos) const
{}

void Dynamic::update_health(int d_hp)
{}

int Dynamic::get_health() const
{}

#include "Dynamic.h"
#include <cmath>
#include <SFML/Graphics.hpp>
#include <iostream>
Dynamic::Dynamic(sf::Vector2f spawn_pos, int hp): health {hp}, Element(spawn_pos)
{}
//Element(x_pos, y_pos, texture)

void Dynamic::move(const sf::Vector2f& vel)
{
    sprite.move(vel);
}

void Dynamic::shoot_projectile(const sf::Vector2f& pos, const sf::Vector2f& vel) const
{

}//TODO: just a stub, projectiles are shot from Game.cc atm

// Returns normalized vector from start_pos to end_pos
sf::Vector2f Dynamic::calculate_direction(sf::Vector2f start_pos, sf::Vector2f end_pos) const
{
    sf::Vector2f dir{end_pos - start_pos};
    float length = std::sqrt(std::pow(dir.x, 2) + std::pow(dir.y, 2));
    sf::Vector2f norm_dir{dir.x / length, dir.y / length};
    return norm_dir;
}

void Dynamic::collision(Element* const other)
{}

void Dynamic::update_health(int d_hp)
{
    std::cout << health << std::endl;
    health += d_hp;
}//TODO: just a stub, make it change the health variable

int Dynamic::get_health() const
{
    return health;
}//TODO: just a stub, make it increase health

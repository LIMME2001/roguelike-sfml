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
    health += d_hp;
}//TODO: just a stub, make it change the health variable

int Dynamic::get_health() const
{
    return health;
}//TODO: just a stub, make it increase health

bool Dynamic::check_distance() //pythagoras sats
{
    sf::Vector2f xp_coords = get_pos();
    sf::Vector2f player_coords = player_pointer->get_pos();
    int pickup_radius = player_pointer->get_pickup_radius();
    float dx = xp_coords.x - player_coords.x;
    float dy = xp_coords.y - player_coords.y;
    float distance = std::sqrt(dx * dx + dy * dy);
    if (distance < pickup_radius) {
        return true;
    }
    else {
        return false;
    }
}

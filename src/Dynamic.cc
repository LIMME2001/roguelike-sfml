#include "Dynamic.h"
#include "Player.h"
#include <cmath>
#include <SFML/Graphics.hpp>
#include <iostream>
Dynamic::Dynamic(sf::Vector2f spawn_pos, int hp, float speed): Element(spawn_pos), health {hp}, speed{speed}
{}

void Dynamic::move(const sf::Vector2f& vel)
{
    sprite.move(vel * speed);
}

void Dynamic::update_health(int d_hp)
{
    sf::Time seconds = damage_clock.getElapsedTime();
    if ( seconds.asSeconds() >= damage_frequency ) {        // damage_frequenzy unique for every entity
        
        // Update health if conditions met
        health += d_hp;

        // Update damage_clock to hinder insta-death
        sf::Time elapsed { damage_clock.restart() };
    
    }
}

int Dynamic::get_health() const
{
    return health;
}

bool Dynamic::check_distance() //pythagoras sats
{
    sf::Vector2f xp_coords = get_pos();
    sf::Vector2f player_coords = player_pointer->get_pos();
    int pickup_radius = static_cast<Player*>(player_pointer)->get_pickup_radius();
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

#include "Shooter.h"

#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"
#include "SoundManager.h"
#include <cmath>
#include <iostream>

#include <SFML/System/Time.hpp>


using namespace std;

Shooter::Shooter(sf::Vector2f spawn_pos, int HPspawn, Element* temp_player_pointer) : Enemy(spawn_pos, HPspawn, temp_player_pointer), projectile_speed(2.5)
{
    //player_pointer = temp_player_pointer;
    sprite.setTexture(TextureManager::load("resources/images/shootersmall.png"));
    sf::FloatRect rect = sprite.getGlobalBounds();
    sprite.setOrigin(rect.width / 2, rect.height / 2);
    index = 2;
}

void Shooter::update()
{
    if (check_distance()) {
        move(dir * 3.0f);
    }
}

int Shooter::get_move_radius()
{
    return move_radius;
}


bool Shooter::check_distance() //pythagoras sats
{
    sf::Vector2f shooter_coords = get_pos();
    sf::Vector2f player_coords = player_pointer->get_pos();
    float dx = shooter_coords.x - player_coords.x;
    float dy = shooter_coords.y - player_coords.y;
    float distance = std::sqrt(dx * dx + dy * dy);
    if (distance > get_move_radius()) {
        return true;
    }
    else {
        return false;
    }
}


/*void Shooter::collision(Element* const other) {

    //Shooter collide with obstacle, stand still
    if (dynamic_cast<Obstacle*>(other))
    {
        sf::FloatRect obst_rect = other->get_bounds();
        sf::FloatRect this_rect = get_bounds();

        sf::Vector2f diff_pos = get_pos() - other->get_pos();

        // Angle between shooter and obstacle
        float angle{std::atan2(-1 * diff_pos.y, diff_pos.x) * 45 / atan(1)}; // 45/atan(1)==180/pi;

        // Move to closest side of obstacle
        if (angle > -45 && angle < 45) // right of obst
            move(sf::Vector2f(obst_rect.left + obst_rect.width - this_rect.left, 0));
        else if (angle < -45 && angle > -135) // bottom of obst
            move(sf::Vector2f(0, obst_rect.top + obst_rect.height - this_rect.top));
        else if (angle > 45 && angle < 135) // top of obst
            move(sf::Vector2f(0, obst_rect.top - this_rect.top - this_rect.height));
        else // Left of obst
            move(sf::Vector2f(obst_rect.left - this_rect.left - this_rect.width, 0));
    }

    //Shooter collide with projectile
    if (dynamic_cast<Projectile*>(other))
    {
        if (dynamic_cast<Projectile*>(other)->get_player_shot())
        {
            update_health(-1);
        }
    }

    //Shooter collide with Player
    if (dynamic_cast<Player*>(other))
    {
    }

    if (get_health() <= 0)
    {
        SoundManager::play("resources/music/oof2.ogg");
        removed = true;
    }
}*/

// shoot_projectile checks if Shooter should shoot, projectile is spawnd in game.cc

bool Shooter::shoot_projectile() {

    sf::Time seconds = time_alive.getElapsedTime();

    if ( seconds.asSeconds() >= 2 ) {
        sf::Time elapsed { time_alive.restart() };
        return true;
    }

    return false;
    
}
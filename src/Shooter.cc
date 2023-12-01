#include "Shooter.h"

#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"

#include <cmath>
#include <iostream>

#include <SFML/System/Time.hpp>


using namespace std;

Shooter::Shooter(sf::Vector2f spawn_pos, int HPspawn, Element* temp_player_pointer)
    : Dynamic(spawn_pos, HPspawn), projectile_speed {2.5}
{
    player_pointer = temp_player_pointer;
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
    index = 2;
}

void Shooter::update()
{
    move(dir);
}

void Shooter::collision(Element* const other) {

    //Shooter collide with obstacle, stand still
    if (dynamic_cast<Obstacle*>(other))
    {
        move(sf::Vector2f(-1*dir.x, -1*dir.y));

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
        removed = true;
    }
}

// shoot_projectile checks if Shooter should shoot, projectile is spawnd in game.cc

bool Shooter::shoot_projectile() {

    sf::Time seconds = time_alive.getElapsedTime();

    if ( seconds.asSeconds() >= 2 ) {
        sf::Time elapsed { time_alive.restart() };
        return true;
    }

    return false;
    
}
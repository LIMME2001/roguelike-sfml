#include "Shooter.h"
#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"

#include <cmath>
#include <iostream>


using namespace std;

Shooter::Shooter(sf::Vector2f spawn_pos, int HPspawn, Element* temp_player_pointer) : Dynamic(spawn_pos, HPspawn)
{
    player_pointer = temp_player_pointer;
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
    index = 1;
};

void Shooter::update()
{
if (check_distance()) {
        move(dir*3.0f);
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
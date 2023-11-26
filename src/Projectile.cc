#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Runner.h"
#include "Element.h"
#include "Shooter.h"

#include <cmath>
#include <iostream>

Projectile::Projectile(sf::Vector2f start, sf::Vector2f end, bool player_shot) : speed{5}, player_shot{player_shot}, Dynamic(start, 1)
{
    // Initialize basic sprite stuff
    sprite.setTexture(TextureManager::load("resources/images/projectilesmall.jpg"));
    sf::FloatRect rect = sprite.getLocalBounds();
    sprite.setOrigin(rect.width / 2, rect.height / 2);

    // Sprite position
    x_pos = start.x;
    y_pos = start.y;
    sprite.setPosition(x_pos, y_pos); //TODO: adjust start position so it's centered

    // Sprite velocity
    dir = calculate_direction(start, end);
    vel = sf::Vector2f{dir.x * speed, dir.y * speed};

    // Projectile's rotation
    angle = atan2(dir.y, dir.x);
    sprite.setRotation(angle * 180 / (atan(1) * 4)); //atan(1)*4 = pi
}

void Projectile::update()
{
    move(vel);
}

bool Projectile::get_player_shot() const
{
    return player_shot;
}

void Projectile::collision(Element* const other)
{
    //Projectile collide with obstacle
    if (dynamic_cast<Obstacle*>(other))
    {
        update_health(-1);
        std::cout << "Projectile - obstacle" << std::endl;
    }

    //Projectile collide with Enemy
    if (dynamic_cast<Runner*>(other))
    {
        if (player_shot) {
            update_health(-1);
            std::cout << "Projectile - Runner" << std::endl;
        }

    }

    //Projectile collide with Enemy
    if (dynamic_cast<Shooter*>(other))
    {
        if (player_shot) {
            update_health(-1);
            std::cout << "Projectile - Shooter" << std::endl;
        }
    }

    //Projectile collide with Player
    if (dynamic_cast<Player*>(other))
    {
        if (!player_shot)
        {
            update_health(-1);
            std::cout << "Projectile - Player" << std::endl;
        }
    }

    if (get_health() <= 0)
    {
        removed = true;
    }
}
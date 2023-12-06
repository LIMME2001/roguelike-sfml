#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Runner.h"
#include "Element.h"
#include "Shooter.h"

#include <cmath>
#include <iostream>

Projectile::Projectile(sf::Vector2f start, sf::Vector2f end, bool player_shot) : Dynamic(start, 1), speed{5}, player_shot{player_shot}
{
    // Initialize basic sprite stuff
    if (player_shot) { sprite.setTexture(TextureManager::load("resources/images/playerprojectile.png")); }
    else { sprite.setTexture(TextureManager::load("resources/images/enemyprojectile.png")); }
    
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

    // Screen size
    width = 1080;
    height = 720;
}   

void Projectile::update()
{
    //Check if inside window (getDesktopMode current desktop in fullscreen)
    pos = get_pos();
    if (pos.x < 0 || pos.x > width || pos.y < 0 || pos.y > height)
    {
        removed = true;
    }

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
    }

    //Projectile collide with Enemy
    if (dynamic_cast<Runner*>(other))
    {
        if (player_shot) {
            update_health(-1);
        }

    }

    //Projectile collide with Enemy
    if (dynamic_cast<Shooter*>(other))
    {
        if (player_shot) {
            update_health(-1);
        }
    }

    //Projectile collide with Player
    if (dynamic_cast<Player*>(other))
    {
        if (!player_shot)
        {
            update_health(-1);
        }
    }

    if (get_health() <= 0)
    {
        removed = true;
    }
}
#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Runner.h"
#include "Sprinter.h"
#include "Element.h"
#include "Shooter.h"
#include "Settings.h"

#include <cmath>
#include <iostream>

Projectile::Projectile(sf::Vector2f start, sf::Vector2f end, int hp, float speed, bool player_shot) : Dynamic(start, hp, speed), player_shot{player_shot}
{
    // Initialize basic sprite stuff
    if (player_shot) { sprite.setTexture(TextureManager::load(STRING_SETTINGS["player_proj_image"])); }
    else { sprite.setTexture(TextureManager::load(STRING_SETTINGS["enemy_proj_image"])); }

    sf::FloatRect original_rect = sprite.getLocalBounds();

    sprite.setScale(INT_SETTINGS["proj_size"] / original_rect.width, INT_SETTINGS["proj_size"] / original_rect.height);
    sprite.setOrigin(original_rect.width / 2.0f, original_rect.height / 2.0f);

    // direction to move in
    vel = calculate_direction(start, end);

    // Projectile's rotation
    angle = atan2(vel.y, vel.x);
    sprite.setRotation(angle * 180 / (atan(1) * 4)); //atan(1)*4 = pi

    // Set damage frequency (so that it insta-dies)
    damage_frequency = FLOAT_SETTINGS["projectile_damage_frequency"];

    // Index for projectile to allow for explosion, is used in game.cc
    index = 10;

    // Screen size
    width = INT_SETTINGS["window_width"];
    height = INT_SETTINGS["window_height"];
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

    //Projectil collid with Enemy
    if (dynamic_cast<Sprinter*>(other))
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
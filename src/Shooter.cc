#include "Shooter.h"

#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"
#include "SoundManager.h"
#include <cmath>
#include <iostream>
#include "Settings.h"

using namespace std;

Shooter::Shooter(sf::Vector2f spawn_pos, int HPspawn, float speed, int move_radius, Element* temp_player_pointer) : Enemy(spawn_pos, HPspawn, speed, temp_player_pointer), move_radius{move_radius}
{
    index = 2;
    damage_frequency = FLOAT_SETTINGS["shooter_damage_frequency"];

    sprite.setTexture(TextureManager::load(STRING_SETTINGS["shooter_image"]));
    sf::FloatRect original_rect = sprite.getGlobalBounds();

    // Scale shoter so max(width,height) is shooter_size. Keeps image aspect ratio
    float scale_factor = std::min(INT_SETTINGS["shooter_size"] / original_rect.width, INT_SETTINGS["shooter_size"] / original_rect.height);
    sprite_scale = sf::Vector2f(scale_factor, scale_factor);
    sprite.setScale(scale_factor, scale_factor);
    sprite.setOrigin(original_rect.width / 2.0f, original_rect.height / 2.0f);

}

void Shooter::update()
{
    rotate_towards_player();
    if (check_distance()) {
        move(dir);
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
        enable_shoot = false;    // To disable from shoting towards player
        return true;
    }
    else {

        enable_shoot = true;    // To enable shooting towards player
        return false;
    }
}

// shoot_projectile checks if Shooter should shoot, projectile is spawnd in game.cc

bool Shooter::shoot_projectile() {

    sf::Time seconds = time_alive.getElapsedTime();

    if ( seconds.asSeconds() >= 2 && enable_shoot ) {
        sf::Time elapsed { time_alive.restart() };
        return true;
    }

    return false;

}
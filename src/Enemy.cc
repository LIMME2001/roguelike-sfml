#include "Enemy.h"
#include "Runner.h"
#include "Sprinter.h"
#include "Projectile.h"
#include "SoundManager.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"
#include "Settings.h"
#include <cmath>
#include <iostream>

Enemy::Enemy(sf::Vector2f spawn_pos, int HPspawn, float speed, Element* temp_player_pointer) : Dynamic(spawn_pos, HPspawn, speed)
{
    player_pointer = temp_player_pointer;
};

void Enemy::collision(Element* const other) {

    //Enemy collide with obstacle
    if (dynamic_cast<Obstacle*>(other))
    {
        sf::FloatRect obst_rect = other->get_bounds();
        sf::FloatRect this_rect = get_bounds();

        sf::Vector2f diff_pos = get_pos() - other->get_pos();

        // Angle between enemy and obstacle
        float angle{atan2f(-1 * diff_pos.y, diff_pos.x) * 45 / atanf(1)}; // 45/atan(1)==180/pi;

        // Move to closest side of obstacle
        if (angle > -45 && angle < 45) { // right of obst
            move(sf::Vector2f(obst_rect.left + obst_rect.width - this_rect.left, 0));
        }

        else if (angle < -45 && angle > -135) { // bottom of obst
            move(sf::Vector2f(0, obst_rect.top + obst_rect.height - this_rect.top));
        }

        else if (angle > 45 && angle < 135) { // top of obst
            move(sf::Vector2f(0, obst_rect.top - this_rect.top - this_rect.height));
        }

        else { // Left of obst
            move(sf::Vector2f(obst_rect.left - this_rect.left - this_rect.width, 0));
        }

    }

    //Enemy collide with projectile
    if (dynamic_cast<Projectile*>(other))
    {
        if (dynamic_cast<Projectile*>(other)->get_player_shot())
        {
            update_health(-1);
        }
    }

    //Enemy collide with Player
    if (dynamic_cast<Player*>(other))
    {
        sf::FloatRect player_rect = other->get_bounds();
        sf::FloatRect this_rect = get_bounds();

        sf::Vector2f diff_pos = get_pos() - other->get_pos();

        // Angle between enemy and player
        float angle{atan2f(-1 * diff_pos.y, diff_pos.x) * 45 / atanf(1)}; // 45/atan(1)==180/pi;

        // Move to closest side of player
        if (angle > -45 && angle < 45) { // right of player
            move(sf::Vector2f(player_rect.left + player_rect.width - this_rect.left, 0));
        }

        else if (angle < -45 && angle > -135) { // bottom of player
            move(sf::Vector2f(0, player_rect.top + player_rect.height - this_rect.top));
        }

        else if (angle > 45 && angle < 135) { // top of player
            move(sf::Vector2f(0, player_rect.top - this_rect.top - this_rect.height));
        }

        else { // Left of player
            move(sf::Vector2f(player_rect.left - this_rect.left - this_rect.width, 0));
        }
    }

    if (get_health() <= 0)
    {
        SoundManager::play(STRING_SETTINGS["enemy_death_sound"]);
        removed = true;
    }

}

void Enemy::rotate_towards_player() {

    sf::Vector2f enemy_coords = get_pos();
    sf::Vector2f player_coords = player_pointer->get_pos();
    float dx = player_coords.x - enemy_coords.x;
    float dy = player_coords.y - enemy_coords.y;
    float angle = std::atan2(dy, dx) * 180 / M_PI;

    sf::Vector2f inverted_scale{sprite_scale.x, -1*sprite_scale.y};

    if (angle < 90 && angle > -90) sprite.setScale(sprite_scale);
    else sprite.setScale(inverted_scale);
    sprite.setRotation(angle);
}
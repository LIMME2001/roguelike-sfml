#include "Player.h"
#include "TextureManager.h"
#include <iostream>
#include "Obstacle.h"
#include "Runner.h"
#include "Shooter.h"
#include "Projectile.h"

Player::Player(sf::Vector2f spawn_pos) : Dynamic(spawn_pos)
{
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));

    sf::FloatRect rect = sprite.getLocalBounds();

    sprite.setOrigin(rect.width / 2, rect.height / 2);

    x_pos = 960;
    y_pos = 540;
    sprite.setPosition(x_pos, y_pos); //TODO: adjust start position so it's centered
}

// TODO: Maybe put spawning of new projectiles from Game::handle here instead
void Player::handle()
{
}

void Player::collision(Element* const other)
{
    //Player collide with obstacle, stand still
    if (dynamic_cast<Obstacle*>(other))
    {
        std::cout << "Player hit obstacle" << std::endl;
    }

    //Player collide with projectile, player get xp
    if (dynamic_cast<Projectile*>(other))
    {
        // if (!dynamic_cast<Projectile*>(other)->get_player_shot())
        // {
        //     update_health(-1);
        //     std::cout << "Projectile - Shooter" << std::endl;
        // }
        std::cout << "Player hit Projectile" << std::endl;
    }

    //Projectile collide with Enemy
    if (dynamic_cast<Runner*>(other))
    {
        update_health(-1);
        std::cout << "Player - Runner" << std::endl;
    }

    //Projectile collide with Enemy
    if (dynamic_cast<Shooter*>(other))
    {
        update_health(-1);
        std::cout << "Player - Shooter" << std::endl;
    }

    if (get_health() <= 0)
    {
        removed = true;
    }
}

void Player::increase_xp(int d_xp)
{
    collected_xp += d_xp;
}

int Player::get_xp() const
{
    return collected_xp;
}

// TODO: Put speed/vel/keys from somewhere else. No need to
// create new variables each update.
void Player::update()
{
    float speed{3};
    sf::Vector2f vel[5] = {sf::Vector2(speed, 0.0f), sf::Vector2(0.0f, -speed), sf::Vector2(-speed, 0.0f), sf::Vector2(0.0f, speed)};
    sf::Keyboard::Key keys[5] = {sf::Keyboard::D, sf::Keyboard::W, sf::Keyboard::A, sf::Keyboard::S};
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (sf::Keyboard::isKeyPressed(keys[i]))
        {
            sprite.move(vel[i]);
        }
    }
}
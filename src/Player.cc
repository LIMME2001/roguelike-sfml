#include "Player.h"
#include "TextureManager.h"
#include <iostream>
#include "Obstacle.h"
#include "Runner.h"
#include "Shooter.h"
#include "Projectile.h"

Player::Player(sf::RenderWindow& window, sf::Vector2f spawn_pos) : Dynamic(spawn_pos)
{
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));

    sf::FloatRect rect = sprite.getLocalBounds();

    sprite.setOrigin(rect.width / 2, rect.height / 2);

    w_rect = sf::FloatRect(0,0,window.getSize().x, window.getSize().y);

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
        //std::cout << "Player hit obstacle" << std::endl;
    }

    //Player collide with projectile, player get xp
    if (dynamic_cast<Projectile*>(other))
    {
        if (!dynamic_cast<Projectile*>(other)->get_player_shot())
        {
            update_health(-1);
        }
    }

    //Projectile collide with Enemy
    if (dynamic_cast<Runner*>(other))
    {
        update_health(-1);
    }

    //Projectile collide with Enemy
    if (dynamic_cast<Shooter*>(other))
    {
        update_health(-1);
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

int Player::get_pickup_radius() const
{
    return pickup_radius;
}


// TODO: Put speed/vel/keys from somewhere else. No need to
// create new variables each update.
void Player::update()
{
    float speed{3};
    sf::Vector2f vel[5] = {sf::Vector2(speed, 0.0f), sf::Vector2(0.0f, -speed), sf::Vector2(-speed, 0.0f), sf::Vector2(0.0f, speed)};
    sf::Keyboard::Key keys[5] = {sf::Keyboard::D, sf::Keyboard::W, sf::Keyboard::A, sf::Keyboard::S};

    sf::FloatRect p_rect = sprite.getGlobalBounds();

    for (unsigned int i = 0; i < 4; ++i)
    {
        if (sf::Keyboard::isKeyPressed(keys[i]))
        {
            sprite.move(vel[i]);
            p_rect = sprite.getGlobalBounds();
            if(!(w_rect.contains(sf::Vector2f(p_rect.left, p_rect.top))&w_rect.contains(sf::Vector2f(p_rect.left + p_rect.width, p_rect.top))&w_rect.contains(sf::Vector2f(p_rect.left, p_rect.top + p_rect.height))&w_rect.contains(sf::Vector2f(p_rect.left + p_rect.width, p_rect.top+ p_rect.height))))
            {
                sprite.move(-vel[i]);
            }

        }
    }
}
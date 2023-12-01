#include "Player.h"
#include "TextureManager.h"
#include "SoundManager.h"
#include <iostream>
#include "Obstacle.h"
#include "Runner.h"
#include "Shooter.h"
#include "Projectile.h"

Player::Player(sf::RenderWindow& window, sf::Vector2f spawn_pos) : textures{}, texture_id{0}, is_moving{false}, Dynamic(spawn_pos)
{
    //sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
    sprite.setTexture(TextureManager::load("resources/images/playertextures.png"));
    for (int i = 0; i < 3; ++i)
    {
        hearts[i].setTexture(TextureManager::load("resources/images/hearts/heartmedium.png"));
        sf::FloatRect rect = hearts[i].getGlobalBounds();
        hearts[i].setPosition(sf::Vector2f(rect.width * i + 5 * (i + 1), 10));
    }

    // What area of playertextures.png to use for each animation frame
    int texture_width = 44;
    int texture_height = 64;
    textures[0] = sf::IntRect(13, 4, texture_width, texture_height);
    textures[1] = sf::IntRect(84, 4, texture_width, texture_height);
    textures[2] = sf::IntRect(156, 4, texture_width, texture_height);
    textures[3] = sf::IntRect(14, 82, texture_width, texture_height);
    textures[4] = sf::IntRect(97, 83, texture_width, texture_height);
    textures[5] = sf::IntRect(173, 83, texture_width, texture_height);
    textures[6] = sf::IntRect(248, 83, texture_width, texture_height);


    sprite.setTextureRect(textures[0]);
    sf::FloatRect rect = sprite.getLocalBounds();
    sprite.setOrigin(rect.width / 2, rect.height / 2);
    w_rect = sf::FloatRect(0, 0, window.getSize().x, window.getSize().y);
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
        SoundManager::play("resources/music/gameover2.ogg");
        removed = true;
    }
}

void Player::render(sf::RenderWindow& window)
{
    Element::render(window);
    for (int i = 0; i < health; ++i)
        window.draw(hearts[i]);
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
    if (clock.getElapsedTime().asSeconds() > 0.25)
    {
        if (is_moving)
        {
            texture_id = std::max(3, (texture_id + 1) % 7);
        }
        else
        {
            texture_id = (texture_id + 1) % 3;
        }
        sprite.setTextureRect(textures[texture_id]);
        clock.restart();
    }


    float speed{3};
    sf::Vector2f vel[5] = {sf::Vector2(speed, 0.0f), sf::Vector2(0.0f, -speed), sf::Vector2(-speed, 0.0f), sf::Vector2(0.0f, speed)};
    sf::Keyboard::Key keys[5] = {sf::Keyboard::D, sf::Keyboard::W, sf::Keyboard::A, sf::Keyboard::S};

    sf::FloatRect p_rect = sprite.getGlobalBounds();

    bool has_moved{false};
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (sf::Keyboard::isKeyPressed(keys[i]))
        {
            if (i == 2)
                moving_left = true;
            else if (i == 0)
                moving_left = false;
            has_moved = true;
            sprite.move(vel[i]);
            p_rect = sprite.getGlobalBounds();
            if (!(w_rect.contains(sf::Vector2f(p_rect.left, p_rect.top))&w_rect.contains(sf::Vector2f(p_rect.left + p_rect.width, p_rect.top))&w_rect.contains(sf::Vector2f(p_rect.left, p_rect.top + p_rect.height))&w_rect.contains(sf::Vector2f(p_rect.left + p_rect.width, p_rect.top + p_rect.height))))
            {
                sprite.move(-vel[i]);
            }

        }
    }

    if (moving_left)
        sprite.setScale(-1, 1);
    else
        sprite.setScale(1, 1);
    is_moving = (has_moved ? true : false);
}

// Bör tas bort
bool Player::shoot_projectile() {}
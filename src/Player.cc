#include "Player.h"
#include "TextureManager.h"

Player::Player() : Dynamic()
{
    sprite.setTexture(TextureManager::load("resources/images/player.png"));
    sprite.setScale(0.4, 0.4);

    sf::FloatRect rect = sprite.getLocalBounds();

    sprite.setOrigin(rect.width / 2, rect.height / 2);

    x_pos = 400;
    y_pos = 300;
    sprite.setPosition(x_pos, y_pos); //TODO: adjust start position so it's centered
}

// TODO: Maybe put spawning of new projectiles from Game::handle here instead
void Player::handle()
{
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
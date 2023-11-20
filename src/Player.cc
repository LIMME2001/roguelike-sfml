#include "Player.h"
#include "TextureManager.h"

Player::Player() : Dynamic()
{
    sprite.setTexture(TextureManager::load("resources/images/player.png"));
    sprite.setScale(0.4, 0.4);
    
    sf::FloatRect rect = sprite.getLocalBounds();

    sprite.setOrigin(rect.width/2, rect.height/2);

    x_pos = 400;
    y_pos = 300;
    sprite.setPosition(x_pos, y_pos); //TODO: adjust start position so it's centered
    
    
    
}

void Player::handle()
{
  //koden behöver flyttas för smooth move.
	
    /*
    
    sf::Vector2f direction;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        direction.y -= 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        direction.y += 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        direction.x -= 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        direction.x += 1;
*/
    
}

void Player::increase_xp(int d_xp)
{}//TODO: just a stub, make it change the xp/lvl variable

int Player::collected_xp() const
{}//TODO: just a stub, make it return the sum of all xp collected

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
}//TODO: just a stub
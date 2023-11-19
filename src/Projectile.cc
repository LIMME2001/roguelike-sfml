#include "Projectile.h"
#include "TextureManager.h"

Projectile::Projectile(sf::Vector2f start, sf::Vector2f end) : speed{5}, Dynamic()
{
    x_pos = start.x;
    y_pos = start.y;
    sprite.setPosition(x_pos, y_pos); //TODO: adjust start position so it's centered
    
    sprite.setTexture(TextureManager::load("resources/images/player.png"));
    

}


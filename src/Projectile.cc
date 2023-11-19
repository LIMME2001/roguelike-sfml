#include "Projectile.h"
#include "TextureManager.h"

Projectile::Projectile(sf::Vector2f start, sf::Vector2f end) : speed{5}, Dynamic()
{
    sprite.setTexture(TextureManager::load("resources/images/projectile.jpg"));
    sprite.setScale(0.2, 0.2);

    sf::FloatRect rect = sprite.getLocalBounds();

    sprite.setOrigin(rect.width/2, rect.height/2);
    
    x_pos = start.x;
    y_pos = start.y;
    sprite.setPosition(x_pos, y_pos); //TODO: adjust start position so it's centered

    dir = calculate_direction(start, end);
    
    vel = sf::Vector2f{dir.x*speed,dir.y*speed};
}

void Projectile::update()
{
    move(vel);
}

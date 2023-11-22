#include "Projectile.h"
#include "TextureManager.h"

#include <cmath>

Projectile::Projectile(sf::Vector2f start, sf::Vector2f end) : speed{5}, Dynamic()
{
    // Initialize basic sprite stuff
    sprite.setTexture(TextureManager::load("resources/images/projectilesmall.jpg"));
    sf::FloatRect rect = sprite.getLocalBounds();
    sprite.setOrigin(rect.width / 2, rect.height / 2);

    // Sprite position
    x_pos = start.x;
    y_pos = start.y;
    sprite.setPosition(x_pos, y_pos); //TODO: adjust start position so it's centered

    // Sprite velocity
    dir = calculate_direction(start, end);
    vel = sf::Vector2f{dir.x * speed, dir.y * speed};

    // Projectile's rotation
    //angle = atan2(dir.y, dir.x);
    //sprite.setRotation(angle * 180 / (atan(1) * 4)); //atan(1)*4 = pi
}

void Projectile::update()
{
    move(vel);
}

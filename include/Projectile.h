#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <SFML/Graphics.hpp>
#include "Dynamic.h"

class Projectile : public Dynamic
{
public:
    Projectile(sf::Vector2f start, sf::Vector2f end);
    void update() override;
    void collision(Element* const other) override;

private:
    float speed;
    float angle;
    
    sf::Vector2f vel;
};

#endif
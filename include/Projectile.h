#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <SFML/Graphics.hpp>
#include "Dynamic.h"

class Projectile : public Dynamic
{
public:
    Projectile(sf::Vector2f start, sf::Vector2f end, bool player_shot = false);
    void update() override;
    void collision(Element* const other) override;
    bool get_player_shot() const;

private:
    float speed;
    float angle;
    bool player_shot;

    sf::Vector2f vel;
};

#endif
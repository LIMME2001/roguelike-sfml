#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <SFML/Graphics.hpp>
#include "Dynamic.h"

class Projectile : public Dynamic
{
public:
    Projectile(sf::Vector2f start, sf::Vector2f end, int hp = 1, int speed = 1, bool player_shot = false);
    void update() override;
    void collision(Element* const other) override;
    bool get_player_shot() const;

private:
    sf::Vector2f pos;
    float angle;
    bool player_shot;
    float width;
    float height;

    sf::Vector2f vel;
};

#endif
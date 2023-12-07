#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <SFML/Graphics.hpp>
#include "Dynamic.h"

class Projectile : public Dynamic
{
public:
    Projectile(sf::Vector2f start, sf::Vector2f end, int hp = 1, float speed = 1.0f, bool player_shot = false);
    void update() override;
    void collision(Element* const other) override;
    bool get_player_shot() const;

private:
    sf::Vector2f pos;
    sf::Vector2f vel;
    float angle;
    bool player_shot;
    float width;
    float height;
};

#endif
#ifndef SHOOTER_H
#define SHOOTER_H

#include "Dynamic.h"
#include "Xp.h"
#include "Projectile.h"
// =============================
#include <SFML/System/Clock.hpp>
// =============================
class Shooter : public Dynamic {
public:

    Shooter(sf::Vector2f spawn_pos = sf::Vector2f(0, 0), int HPspawn = 1, Element* temp_player_pointer = nullptr);

    void update();
    void collision(Element* const other) override;

    void shoot_projectile(const sf::Vector2f& pos);

private:

    sf::Clock time_alive;
    float projectile_speed;

};

#endif
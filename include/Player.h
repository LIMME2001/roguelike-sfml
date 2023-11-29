#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include "Dynamic.h"

class Player : public Dynamic
{
public:
    Player(sf::RenderWindow& window, sf::Vector2f spawn_pos = sf::Vector2f(0, 0));
    void handle(); // oklart
    void update(); // oklart
    void increase_xp(int d_xp);
    int get_xp() const;
    void collision(Element* const other) override;
    int get_pickup_radius() const override;



private:
    sf::FloatRect w_rect;
    int pickup_radius = 100;
    int collected_xp;
};

#endif
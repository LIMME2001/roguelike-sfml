#ifndef EXPLOSION_H
#define EXPLOSION_H
// ================
#include "Static.h"

#include <SFML/Graphics.hpp>
// ================

class Explosion : public Static
{

public:

    // CONSTRUCTORS
    Explosion(sf::Vector2f spawn_pos);    // player_shot determines which sprite the explosion should have

    // INHERITED FUNCTIONS
    void update();

    // MEMBERFUNCTIONS

private:

    // HANDLE ANIMATION
    sf::IntRect textures[8];    // Contains every sepperate texture-fase for the animation
    sf::Clock animation_clock;  // Used to handle animation speed.
    int texture_id;             // Used to remember which animation-frame explosion currently is at.

    // HANDLE REMOVE
    sf::Clock life_cycle;       // Used to remove explosion after a specific time

};

#endif
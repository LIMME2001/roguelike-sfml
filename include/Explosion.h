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
    Explosion(sf::Vector2f spawn_pos, bool machine);    // player_shot determines which sprite the explosion should have

    // INHERITED FUNCTIONS
    void update();

    // MEMBERFUNCTIONS

private:

    // HANDLE ANIMATION
    sf::IntRect textures[8];    // Contains every sepperate texture-fase for the animation
    sf::Clock animation_clock;  // Used to handle animation speed.

    float animation_speed;      // used to determine how fast animation should go. Different for different types
    int texture_id;             // Used to remember which animation-frame explosion currently is at.

    bool animation_type;        // Use different stop conditions depending on explosion/blood

    // HANDLE REMOVE
    sf::Clock life_cycle;       // Used to remove explosion after a specific time

};

#endif
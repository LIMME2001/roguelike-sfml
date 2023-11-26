#ifndef OBSTACLE_H
#define OBSTACLE_H
// =============
#include "Static.h"
// =============
#include <SFML/Graphics.hpp>

class Obstacle : public Static {

public:

    // CONSTRUCTOR(S)
    Obstacle(int = 1, int = 1, sf::Vector2f spawn_pos = sf::Vector2f(0, 0));
    ~Obstacle() = default;

    // MEMBERFUNCTION(S)


private:

};

// =============
#endif
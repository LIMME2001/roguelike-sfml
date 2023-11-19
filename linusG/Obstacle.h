#ifndef OBSTACLE_H
#define OBSTACLE_H
// =============
#include "Static.h"
// =============
#include <SFML/Graphics.hpp>

class Obstacle : private Static {

    public:

        // CONSTRUCTOR(S)
        Obstacle(float width, float height);
        ~Obstacle() = default;

        // MEMBERFUNCTION(S)

    private:

        float width;
        float height;

}

// =============
#endif
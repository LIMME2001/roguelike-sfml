#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include "Dynamic.h"

class Player : public Dynamic
{
public:
    Player();
    void handle(); // oklart
    void update(); // oklart

    void increase_xp(int d_xp);
    int collected_xp() const;

private:
    int pickup_radius;
};

#endif
#ifndef SPRINTER_H
#define SPRINTER_H

#include "Enemy.h"
#include "Xp.h"

class Sprinter : public Enemy
{
    public:
        Sprinter(sf::Vector2f spawn_pos = sf::Vector2f(0, 0), int HPspawn = 1, float speed = 1.0f, Element* temp_player_pointer = nullptr); 
        void update() override;
};
#endif
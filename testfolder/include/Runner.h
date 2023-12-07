#ifndef RUNNER_H
#define RUNNER_H

#include "Enemy.h"
#include "Xp.h"

class Runner : public Enemy 
{
    public:
        Runner(sf::Vector2f spawn_pos = sf::Vector2f(0,0), int HPspawn = 1, float speed = 1.0f, Element* temp_player_pointer = nullptr);
        void update() override;
};


#endif
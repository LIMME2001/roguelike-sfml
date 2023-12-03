#ifndef ENEMY_H
#define ENEMY_H

#include "Dynamic.h"
#include "Xp.h"

class Enemy : public Dynamic
{
    public:
        Enemy(sf::Vector2f spawn_pos = sf::Vector2f(0,0), int HPspawn = 1, Element* temp_player_pointer = nullptr);

        virtual void update() = 0;
        void collision(Element* const other) override;

    protected:
        Element* player_pointer;

    
};

#endif
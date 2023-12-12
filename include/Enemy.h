#ifndef ENEMY_H
#define ENEMY_H

#include "Dynamic.h"
#include "Xp.h"

class Enemy : public Dynamic
{
    public:
        Enemy(sf::Vector2f spawn_pos, int HPspawn, float speed, Element* temp_player_pointer);

        virtual void update() = 0;
        void collision(Element* const other) override;
        void rotate_towards_player();
    protected:
        sf::Vector2f sprite_scale;
};

#endif
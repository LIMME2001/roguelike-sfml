#ifndef SHOOTER_H
#define SHOOTER_H

#include "Enemy.h"
#include "Xp.h"
#include "Projectile.h"
// =============================
#include <SFML/System/Clock.hpp>
// =============================
class Shooter : public Enemy 
{
    public:
        Shooter(sf::Vector2f spawn_pos = sf::Vector2f(0,0), int HPspawn = 1, float speed = 1, int move_radius = 100, Element* temp_player_pointer = nullptr);
        void update() override;
	    bool check_distance();
        int get_move_radius();
        
        bool shoot_projectile();

    private:

        sf::Clock time_alive;
        int move_radius;
        
        bool enable_shoot;  // To enable shooting towards player
};

#endif
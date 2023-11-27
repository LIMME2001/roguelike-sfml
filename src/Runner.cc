#include "Runner.h"
#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"

#include <cmath>
#include <iostream>


using namespace std;

Runner::Runner(sf::Vector2f spawn_pos) : Dynamic(spawn_pos)
{
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
    
    sprite.setPosition(spawn_pos);
}

// TODO: Look if sprite from Element.h can be used (sprite.move) instead
// of runner_x, runner_y. For direction use Dynamic::calculate_direction instead.
void Runner::move_to_player() {}

// TODO: Look to use Dynamic::update_health instead.
void Runner::decreaseHP() {}
bool Runner::check_dead() {}

XP Runner::createXP() {}

void Runner::update() {
    move(dir);
}

void Runner::collision(Element* const other) {

    //Runner collide with obstacle, stand still
    if (dynamic_cast<Obstacle*>(other))
    {
        //std::cout << "Runner - obstacle" << std::endl;
    }

    //Runner collide with projectile
    if (dynamic_cast<Projectile*>(other))
    {
        if (dynamic_cast<Projectile*>(other)->get_player_shot())
        {
            update_health(-1);
            std::cout << "Projectile - Shooter" << std::endl;
        }
        std::cout << "Runner - Projectile" << std::endl;
    }

    //Runner collide with Player
    if (dynamic_cast<Player*>(other))
    {
        std::cout << "Runner - Player" << std::endl;
    }

    if (get_health() <= 0)
    {
        removed = true;
    }
}
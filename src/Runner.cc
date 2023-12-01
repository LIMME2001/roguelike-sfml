#include "Runner.h"
#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"

#include <cmath>
#include <iostream>


using namespace std;

Runner::Runner(sf::Vector2f spawn_pos, int HPspawn, Element* temp_player_pointer) : Dynamic(spawn_pos, HPspawn)
{
    player_pointer = temp_player_pointer;
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
    index = 1;
}

void Runner::update() {
    move(dir);
}

void Runner::collision(Element* const other)
{

    //Runner collide with obstacle, stand still
    if (dynamic_cast<Obstacle*>(other))
    {
        move(sf::Vector2f(-1*dir.x, -1*dir.y));
    }

    //Runner collide with projectile
    if (dynamic_cast<Projectile*>(other))
    {
        if (dynamic_cast<Projectile*>(other)->get_player_shot())
        {
            update_health(-1);
        }
    }

    //Runner collide with Player
    if (dynamic_cast<Player*>(other))
    {
    }

    if (get_health() <= 0)
    {
        removed = true;
    }
}

// Bör tas bort
bool Runner::shoot_projectile() {}
#include "Runner.h"
#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"

#include <cmath>
#include <iostream>


using namespace std;

Runner::Runner(int Xspawn, int Yspawn, int HPspawn, sf::Vector2f spawn_pos) : runner_x(Xspawn), runner_y(Yspawn), runner_HP(HPspawn), Dynamic(spawn_pos), index(1)
{
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
}

// TODO: Look if sprite from Element.h can be used (sprite.move) instead
// of runner_x, runner_y. For direction use Dynamic::calculate_direction instead.
void Runner::move_to_player(int playerX, int playerY) {

    //riktning mot spelaren
    int dx = playerX - runner_x;
    int dy = playerY - runner_y;

    //avstånd mellan runner och spelaren
    double distance = sqrt((dx ^ 2) + (dy ^ 2));
    if (distance != 0) {                        //normalisering
        dx /= distance;
        dy /= distance;
    }

    double movment_speed (1.5);
    //uppdatering av positionen av runner inför flyttning mot spelaren
    runner_x += static_cast<int>(dx * movment_speed);
    runner_y += static_cast<int>(dy * movment_speed);
}

// TODO: Look to use Dynamic::update_health instead.
void Runner::decreaseHP(int damage) {
    runner_HP -= damage;            //minska HP med given skada
    if (runner_HP <= 0) {
        createXP();                 //skapas en XP-instans då runner dör
    }
}

bool Runner::check_dead() {
    return runner_HP <= 0;          //returnera true om HP är mindre/lika med noll
}

XP Runner::createXP() {
    XP instance_xp{runner_x, runner_y, 20};     //skapas en XP-instnas med runner död-position och value 20 exempelvis.
    return instance_xp;
}

void Runner::update() {
    move(dir);
}

void Runner::collision(Element* const other) {

    //Runner collide with obstacle, stand still
    if (dynamic_cast<Obstacle*>(other))
    {
        std::cout << "Runner - obstacle" << std::endl;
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
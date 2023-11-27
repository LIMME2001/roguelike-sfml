#include "Shooter.h"
#include "Projectile.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"

#include <cmath>
#include <iostream>


using namespace std;

Shooter::Shooter(int Xspawn, int Yspawn, int HPspawn, sf::Vector2f spawn_pos) : shooter_x(Xspawn), shooter_y(Yspawn), shooter_HP(HPspawn), Dynamic(spawn_pos), index(1)
{
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
};

// TODO: Look if sprite from Element.h can be used (sprite.move) instead
// of runner_x, runner_y. For direction use Dynamic::calculate_direction instead.
void Shooter::move_to_player(int playerX, int playerY) {

    //riktning mot spelaren
    int dx = playerX - shooter_x;
    int dy = playerY - shooter_y;

    //avstånd mellan shooter och spelaren
    double distance = sqrt((dx ^ 2) + (dy ^ 2));
    if (distance != 0) {                        //normalisering
        dx /= distance;
        dy /= distance;
    }

    double movment_speed (0.7);
    //uppdatering av positionen av shooter inför flyttning mot spelaren
    shooter_x += static_cast<int>(dx * movment_speed);
    shooter_y += static_cast<int>(dy * movment_speed);
}

bool Shooter::check_dead() {
    return shooter_HP <= 0;          //returnera true om HP är mindre/lika med noll
}

XP Shooter::createXP() {

    XP instance_xp(shooter_x, shooter_y, 30);     //skapas en XP-instnas med shooter död-position och value 30 exempelvis.
}

// TODO: Look to use Dynamic::update_health instead.
void Shooter::decreaseHP(int damage) {
    shooter_HP -= damage;            //minska HP med given skada

    if (shooter_HP <= 0) {
        createXP();                 //skapas en XP-instans då shooter dör
    }
}

void Shooter::collision(Element* const other) {

    //Shooter collide with obstacle, stand still
    if (dynamic_cast<Obstacle*>(other))
    {
        std::cout << "Shooter - obstacle" << std::endl;
    }

    //Shooter collide with projectile
    if (dynamic_cast<Projectile*>(other))
    {
        if (dynamic_cast<Projectile*>(other)->get_player_shot())
        {
            update_health(-1);
            std::cout << "Projectile - Shooter" << std::endl;
        }
        std::cout << "Shooter - Projectile" << std::endl;
    }

    //Shooter collide with Player
    if (dynamic_cast<Player*>(other))
    {
        std::cout << "Shooter - Player" << std::endl;
    }

    if (get_health() <= 0)
    {
        removed = true;
    }
}
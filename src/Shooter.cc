#include "Shooter.h"
#include <cmath>

using namespace std;

Shooter::Shooter(int Xspawn, int Yspawn, int HPspawn) : shooter_x(Xspawn), shooter_y(Yspawn), shooter_HP(HPspawn) {};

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

/*bool Shooter::check_collision(int playerX, int playerY, int playerWidth, int playerHeight) {

    //hitbox av shooter
    int shooterLeft = shooter_x;
    int shooterRight = shooter_x +  shooter bredd ;
    int shooterTop = shooter_y +  shooter höjd ;
    int shooterBottom = shooter_y;

    //hitbox av spelaren
    int playerLeft = playerX;
    int playerRight = playerX + playerWidth;
    int playerTop = playerY + playerHeight;
    int playerBottom = playerY;

    if (shooterLeft <= playerRight &&
        shooterRight >= playerLeft &&
        shooterBottom <= playerTop &&
        shooterTop >= playerBottom) {

        return true;

    }

    return false;
};*/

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

/*void Shooter::shoot_player(int playerX, int playerY) {

    Projectile projectile(shooter_x, shooter_y);  //skapa en instans av projektil med shooter position
    //inte klar än!
};*/

#include "Runner.h"
#include <cmath>
#include "TextureManager.h"
#include <iostream>

using namespace std;

Runner::Runner(int Xspawn, int Yspawn, int HPspawn) : runner_x(Xspawn), runner_y(Yspawn), runner_HP(HPspawn) 
{    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
}

/*bool Runner::check_collision(int playerX, int playerY, int playerWidth, int playerHeight) {

    //hitbox av Runner
    int RunnerLeft = runner_x;
    int RunnerRight = runner_x + runner_width;
    int RunnerTop = runner_y + runner_height;
    int RunnerBottom = runner_y;

    //hitbox av spelaren
    int playerLeft = playerX;
    int playerRight = playerX + playerWidth;
    int playerTop = playerY + playerHeight;
    int playerBottom = playerY;

    if (RunnerLeft <= playerRight &&
        RunnerRight >= playerLeft &&
        RunnerBottom <= playerTop &&
        RunnerTop >= playerBottom) {

        return true;

    }

    return false;
};*/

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

/*void Runner::attack_player(int& playerHP) {

    if (check_collision == true) {
        playerHP -= 10;          //här minskas med 10 som ett ex.
    };
};*/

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
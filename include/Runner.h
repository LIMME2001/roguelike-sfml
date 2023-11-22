#ifndef RUNNER_H
#define RUNNER_H

#include "Xp.h"

class Runner {

public:
    Runner(int Xspawn, int Yspawn, int HPspawn);

    void attack_player(int& playerHP);
    void decreaseHP(int damage);
    void move_to_player(int playerX, int playerY);

    bool check_dead();
    bool check_collision(int playerX, int playerY, int playerWidth, int playerHeight);

    XP createXP();

private:
    int runner_HP;
    int runner_x;
    int runner_y;
};
#endif
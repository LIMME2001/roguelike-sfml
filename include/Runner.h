#ifndef RUNNER_H
#define RUNNER_H

#include "Dynamic.h"
#include "Xp.h"

class Runner : public Dynamic {

public:
    Runner(int Xspawn, int Yspawn, int HPspawn, sf::Vector2f spawn_pos = sf::Vector2f(0, 0));

    void attack_player(int& playerHP);
    void decreaseHP(int damage);
    void move_to_player(int playerX, int playerY);

    bool check_dead();
    bool check_collision(int playerX, int playerY, int playerWidth, int playerHeight);
    void collision(Element* const other) override;


    XP createXP();
    void update();

private:
    int runner_HP;
    int runner_x;
    int runner_y;
};
#endif
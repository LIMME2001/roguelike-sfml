#ifndef SHOOTER_H
#define SHOOTER_H

#include "Xp.h"

class Shooter : public Dynamic {
public:

    Shooter(int Xspawn, int Yspawn, int HPspawn, sf::Vector2f spawn_pos = sf::Vector2f(0, 0));

    void move_to_player(int playerX, int playerY);
    void decreaseHP(int damage);
    void shoot_player(int playerX, int playerY);

    bool check_dead();
    bool check_collision(int playerX, int playerY, int playerWidth, int playerHeight);
    void collision(Element* const other) override;

    void update();
    XP createXP();

private:
    int shooter_HP;
    int shooter_x;
    int shooter_y;
};

#endif
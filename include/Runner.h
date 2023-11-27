#ifndef RUNNER_H
#define RUNNER_H

#include "Dynamic.h"
#include "Xp.h"

class Runner : public Dynamic {

public:
    Runner(sf::Vector2f spawn_pos = sf::Vector2f(0, 0));

    void attack_player();
    void decreaseHP();
    void move_to_player();

    bool check_dead();
    bool check_collision();
    void collision(Element* const other) override;


    XP createXP();
    void update();

private:
    int xp_value;

};
#endif
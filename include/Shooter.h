#ifndef RUNNER_H
#define RUNNER_H

class Shooter {
public:
    Shooter(/*parametrar*/);
    void move_to_player(/*parametrar*/);
    void decreaseHP(/*parametrar*/);
    void shoot_player(/*parametrar*/);
    bool check_dead(/*parametrar*/);
    void createXP(/*parametrar*/);
};

#endif
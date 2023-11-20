#ifndef RUNNER_H
#define RUNNER_H

#include "Dynamic.h"


class Runner : public Dynamic
{
public:

    Runner(/*parametrar*/);

    void attack_player(/*parametrar*/);

    void decreaseHP(/*parametrar*/);

    void move_to_player(/*parametrar*/);

    bool check_dead(/*parametrar*/);

    void createXP(/*parametrar*/);
};

#endif
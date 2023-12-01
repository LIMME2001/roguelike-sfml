#ifndef RUNNER_H
#define RUNNER_H

#include "Dynamic.h"
#include "Xp.h"

class Runner : public Dynamic {

public:
    Runner(sf::Vector2f spawn_pos = sf::Vector2f(0, 0), int HPspawn = 1, Element* temp_player_pointer = nullptr);

    void update();
    void collision(Element* const other) override;

    // Bör tas bort
    bool shoot_projectile() override;

private: 
    int xp_value;

};


#endif
#ifndef SHOOTER_H
#define SHOOTER_H

#include "Dynamic.h"
#include "Xp.h"

class Shooter : public Dynamic {
public:

    Shooter(sf::Vector2f spawn_pos = sf::Vector2f(0, 0), int HPspawn = 1, Element* temp_player_pointer = nullptr);

    void update();
    void collision(Element* const other) override;
	bool check_distance() override;
    int get_move_radius();

private:
    int move_radius = 300;
};

#endif
#ifndef XP_H
#define XP_H

#include "Player.h"

class XP : public Dynamic {

public:
    XP(sf::Vector2f spawn_pos = sf::Vector2f(0, 0), int value = 1);

    int get_xp_value() const;

    void update();
    void collision(Element* const other) override;

    // Bör tas bort
    bool shoot_projectile() override;

private:
    int XP_value;
};
#endif
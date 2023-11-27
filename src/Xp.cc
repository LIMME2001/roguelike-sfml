#include "Xp.h"
#include "TextureManager.h"
#include "Player.h"
#include "Element.h"

#include <cmath>
#include <iostream>


using namespace std;

XP::XP(sf::Vector2f spawn_pos, int value) : XP_value (value), Dynamic(spawn_pos) {
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
};

int XP::get_xp_value() const
{
    return XP_value;
}

void XP::update() {
    move(dir);
}

void XP::collision(Element* const other) {

    //XP collide with Player, player get xp
    if (dynamic_cast<Player*>(other))
    {
        update_health(-1);
    }

    if (get_health() <= 0)
    {
        removed = true;
    }
}
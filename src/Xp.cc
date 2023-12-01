#include "Xp.h"
#include "TextureManager.h"
#include "SoundManager.h"
#include "Player.h"
#include "Element.h"

#include <cmath>
#include <iostream>


using namespace std;

XP::XP(sf::Vector2f spawn_pos, int value) : XP_value (value), Dynamic(spawn_pos) {
    sprite.setTexture(TextureManager::load("resources/images/XP.png"));
    sprite.setScale(1.5, 1.5);
};

int XP::get_xp_value() const
{
    return XP_value;
}

void XP::update() {
    if (check_distance()) {
        move(dir * 3.0f);
    }
}

void XP::collision(Element* const other) {

    //XP collide with Player, player get xp
    if (dynamic_cast<Player*>(other))
    {
        update_health(-1);
    }

    if (get_health() <= 0)
    {
        SoundManager::play("resources/music/xp2.ogg");
        removed = true;
    }
}

// Bör tas bort
bool XP::shoot_projectile() {}
#include "Xp.h"
#include "TextureManager.h"
#include "SoundManager.h"
#include "Player.h"
#include "Element.h"
#include "Settings.h"

#include <cmath>
#include <iostream>


using namespace std;

XP::XP(sf::Vector2f spawn_pos, int hp, float speed, int xp_value) : Dynamic(spawn_pos, hp, speed), XP_value (xp_value) {
    
    // Set damage frequency (so it dies instantly)
    damage_frequency = FLOAT_SETTINGS["xp_damage_frequency"];

    sprite.setTexture(TextureManager::load(STRING_SETTINGS["xp_image"]));
    sprite.setScale(1.5, 1.5);

};

int XP::get_xp_value() const
{
    return XP_value;
}

void XP::update() {
    if (check_distance()) {
        move(dir);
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
        SoundManager::play(STRING_SETTINGS["xp_pick_up_sound"]);
        removed = true;
    }
}
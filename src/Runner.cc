#include "Runner.h"
#include "Projectile.h"
#include "SoundManager.h"
#include "TextureManager.h"
#include "Obstacle.h"
#include "Player.h"
#include "Element.h"
#include "Settings.h"

#include <cmath>
#include <iostream>


using namespace std;

Runner::Runner(sf::Vector2f spawn_pos, int HPspawn, float speed, Element* temp_player_pointer) : Enemy(spawn_pos, HPspawn, speed, temp_player_pointer)
{
    sprite.setTexture(TextureManager::load(STRING_SETTINGS["runner_image"]));
    sf::FloatRect rect = sprite.getGlobalBounds();
    sprite.setOrigin(rect.width / 2, rect.height / 2);
    index = 1;

    // Set damage_frequency
    damage_frequency = 1;
}

void Runner::update() {
    move(dir);
    rotate_towards_player();
}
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
    index = 1;

    sprite.setTexture(TextureManager::load(STRING_SETTINGS["runner_image"]));
    sf::FloatRect original_rect = sprite.getGlobalBounds();

    // Scale runner so max(width,height) is runner_size. Keeps image aspect ratio
    float scale_factor = std::min(INT_SETTINGS["runner_size"] / original_rect.width, INT_SETTINGS["runner_size"] / original_rect.height);
    sprite_scale = sf::Vector2f(scale_factor, scale_factor);
    sprite.setScale(scale_factor, scale_factor);
    sprite.setOrigin(original_rect.width / 2.0f, original_rect.height / 2.0f);

    // Set damage_frequency
    damage_frequency = FLOAT_SETTINGS["runner_damage_frequency"];
}

void Runner::update() {
    move(dir);
    rotate_towards_player();
}
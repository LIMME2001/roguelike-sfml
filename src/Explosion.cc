// INCLUDES =================
#include "Explosion.h"

#include "TextureManager.h"
#include "Settings.h"
// ==========================

// CONSTRCUTOR
Explosion::Explosion(sf::Vector2f spawn_pos) : Static(spawn_pos), texture_id {0}
{
    
    // HANDLE TEXTURE AND SPRITE ====================================


    sprite.setTexture(TextureManager::load(STRING_SETTINGS["player_explosion_texture"]));   // If we use same texture regardless who shot
    //if (player_shot) { sprite.setTexture(TextureManager::load(STRING_SETTINGS["player_explosion_texture"])); }    // Obs: Finns inte i settings än! Behöver path
    //else { sprite.setTexture(TextureManager::load(STRING_SETTINGS["enemy_explosion_texture"])); }                 // Obs: Finns inte i settings än! Behöver path


    // Disecting explosion texture into animation-frames
    // Every measurment is in pixels, using the program GIMP to measure.

    int texture_width = 16;
    int texture_height = 16;
    textures[0] = sf::IntRect(5, 3, texture_width, texture_height);
    textures[1] = sf::IntRect(21, 3, texture_width, texture_height);
    textures[2] = sf::IntRect(37, 3, texture_width, texture_height);
    textures[3] = sf::IntRect(53, 3, texture_width, texture_height);
    textures[4] = sf::IntRect(69, 3, texture_width, texture_height);
    textures[5] = sf::IntRect(85, 3, texture_width, texture_height);
    textures[6] = sf::IntRect(101, 3, texture_width, texture_height);
    textures[7] = sf::IntRect(117, 3, texture_width, texture_height);

    // Set start-texture:
    sprite.setTextureRect(textures[0]);
    sf::FloatRect rect = sprite.getLocalBounds();
    sprite.setOrigin(rect.width / 2, rect.height / 2);

    sf::Vector2f scale = sprite.getScale();
    sprite.setScale(scale.x * 2, scale.y * 2);

    // ================================================================

    // Set spawnpoint
    sprite.setPosition( spawn_pos );

}

void Explosion::update()
{
   // Animate explosion

    if ( animation_clock.getElapsedTime().asSeconds() > FLOAT_SETTINGS["explosion_animation_speed"] )
    {

        texture_id = texture_id + 1;
        sprite.setTextureRect(textures[texture_id]);

        sf::Vector2f scale = sprite.getScale();
        sprite.setScale(scale.x * 1.12, scale.y * 1.12);

        animation_clock.restart();
   
    }

    // handle remove
    if ( texture_id == 7 ) { removed = true; }

}

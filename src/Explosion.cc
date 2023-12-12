// INCLUDES =================
#include "Explosion.h"

#include "TextureManager.h"
#include "Settings.h"
// ==========================

// CONSTRCUTOR
Explosion::Explosion(sf::Vector2f spawn_pos, bool machine) : Static(spawn_pos), texture_id {0}, animation_type{machine}
{
    
    // HANDLE TEXTURE AND SPRITE ====================================

    if (machine) {
        
        // Set animation speed
        animation_speed = 0.085;

        sprite.setTexture(TextureManager::load(STRING_SETTINGS["explosion_texture"]));   // If we use same texture regardless who shot

        // Disecting explosion texture into animation-frames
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

    }

    else {

        // Set animation speed
        animation_speed = 0.085;

        sprite.setTexture(TextureManager::load(STRING_SETTINGS["blood_texture"]));   // If we use same texture regardless who shot

        // Disecting explosion texture into animation-frames
        textures[0] = sf::IntRect(2, 4, 16, 16);
        textures[1] = sf::IntRect(21, 5, 16, 16);
        textures[2] = sf::IntRect(40, 2, 23, 23);
        textures[3] = sf::IntRect(67, 2, 25, 23);
        textures[4] = sf::IntRect(95, 1, 33, 24);

    }
   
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
    if ( animation_clock.getElapsedTime().asSeconds() > animation_speed )
    {

        texture_id = texture_id + 1;
        sprite.setTextureRect(textures[texture_id]);

        sf::Vector2f scale = sprite.getScale();
        if (animation_type) { sprite.setScale(scale.x * 1.12, scale.y * 1.12); }    // If type = machine, scale by 1.12
        else { sprite.setScale(scale.x * 1.01, scale.y * 1.01); }                   // else (type = eye), scale by 1.01
        
        animation_clock.restart();
   
    }

    // handle remove
    if ( animation_type && texture_id == 7 ) { removed = true; }
    if ( !animation_type && texture_id == 4 ) { removed = true; }

}

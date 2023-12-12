#include "Obstacle.h"
#include "TextureManager.h"
#include "Static.h"
#include "Settings.h"

// CONSTRCUTOR(S)

Obstacle::Obstacle(sf::Vector2f spawn_pos) : Static(spawn_pos) {
    sprite.setTexture(TextureManager::load(STRING_SETTINGS["obstacle_image"]));

    // Scale the sprite to fit 32x18 obstacles on screen.
    sf::FloatRect original_rect = sprite.getGlobalBounds();
    sprite.setScale(INT_SETTINGS["window_width"] / (32 * original_rect.width), INT_SETTINGS["window_height"] / (18 * original_rect.height));

<<<<<<< HEAD
    // Set the position of the obstacle
    sf::FloatRect scaled_rect = sprite.getGlobalBounds();
    sprite.setPosition(scaled_rect.width * (spawn_pos.x + 0.5f), scaled_rect.height * (spawn_pos.y + 0.5f));
    sprite.setOrigin(original_rect.width / 2.0f, original_rect.height / 2.0f);
}
=======
     // Set the position of the obstacle
    rect = sprite.getGlobalBounds();
    sprite.setPosition(rect.width * spawn_pos.x, rect.height * spawn_pos.y);

}//TODO:
>>>>>>> temp
// MEMBERFUNCTION(S)
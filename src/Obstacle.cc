#include "Obstacle.h"
#include "TextureManager.h"
#include "Static.h"
#include "Settings.h"

// CONSTRCUTOR(S)

Obstacle::Obstacle(sf::Vector2f spawn_pos) : Static(spawn_pos) {
    sprite.setTexture(TextureManager::load(STRING_SETTINGS["obstacle_image"]));

    // Scale the sprite to fit 32x18 obstacles on screen.
    sf::FloatRect rect = sprite.getGlobalBounds();
    sprite.setScale(INT_SETTINGS["window_width"] / (32 * rect.width), INT_SETTINGS["window_height"] / (18 * rect.height));

    // Set the position of the obstacle
    rect = sprite.getGlobalBounds();
    sprite.setPosition(rect.width * spawn_pos.x, rect.height * spawn_pos.y);

}
    sprite.setPosition(x_pos, y_pos);

    //sprite.setScale(0.2f, 0.2f);


}//TODO:

// MEMBERFUNCTION(S)
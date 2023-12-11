#include "Obstacle.h"
#include "TextureManager.h"
#include "Static.h"
#include "Settings.h"

// CONSTRCUTOR(S)

Obstacle::Obstacle(sf::Vector2f spawn_pos) : Static(spawn_pos) {

    sprite.setTexture(TextureManager::load(STRING_SETTINGS["obstacle_image"]));

    sf::FloatRect rect = sprite.getGlobalBounds();
    sprite.setOrigin(rect.width / 2, rect.height / 2);

    int x_pos = rect.width * spawn_pos.x + rect.width / 2;
    int y_pos = rect.width * spawn_pos.y + rect.width / 2;

    sprite.setPosition(x_pos, y_pos);

    //sprite.setScale(0.2f, 0.2f);


}//TODO:

// MEMBERFUNCTION(S)
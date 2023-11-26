#include "Obstacle.h"
#include "TextureManager.h"
#include "Static.h"

// CONSTRCUTOR(S)

Obstacle::Obstacle(int x, int y, sf::Vector2f spawn_pos) : Static(spawn_pos) {

    sprite.setTexture(TextureManager::load("resources/images/bookshelfsmall.png"));

    sf::FloatRect rect = sprite.getGlobalBounds();
    //sprite.setOrigin(rect.width/2, rect.height/2);

    x_pos = /*rect.width/2 +*/ x * rect.width;
    y_pos = /*rect.height/2 +*/ y * rect.height;
    sprite.setPosition(x_pos, y_pos);

}//TODO: Solve setOrigin problem resulting in weird placement of bookshelf.

// MEMBERFUNCTION(S)



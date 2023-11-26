#include "Xp.h"
#include "TextureManager.h"
#include "Player.h"
#include "Element.h"

#include <cmath>
#include <iostream>


using namespace std;

XP::XP(int Xspawn, int Yspawn, int value, sf::Vector2f spawn_pos) : XP_x(Xspawn), XP_y(Yspawn), XP_value (value), Dynamic(spawn_pos) {
    sprite.setTexture(TextureManager::load("resources/images/playersmall.png"));
};

// TODO: Look if sprite from Element.h can be used (sprite.move) instead
// For direction use Dynamic::calculate_direction instead.
void XP::move_to_player(int playerX, int playerY) {

    //riktning mot spelaren
    int dx = playerX - XP_x;
    int dy = playerY - XP_y;

    //avstånd mellan XP och spelaren
    double distance = sqrt((dx ^ 2) + (dy ^ 2));
    if (distance != 0) {                        //normalisering
        dx /= distance;
        dy /= distance;

    }

    double movment_speed (1.5);
    //uppdatering av positionen av XP inför flyttning mot spelaren
    XP_x += static_cast<int>(dx * movment_speed);
    XP_y += static_cast<int>(dy * movment_speed);
};

void XP::update() {
    move(dir);
}

void XP::grow_XP (Player& player, int XP_points) {
    XP_points = (XP_value);
    player.increase_xp(XP_points); //ökar spelarens XP med en funktion från player klassen.
};

void XP::collision(Element* const other) {

    //XP collide with Player, player get xp
    if (dynamic_cast<Player*>(other))
    {
        update_health(-1);
        std::cout << "XP - Player" << std::endl;
    }

    if (get_health() <= 0)
    {
        removed = true;
    }
}
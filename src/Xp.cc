#include "Xp.h"
#include <cmath>

using namespace std;

XP::XP(int Xspawn, int Yspawn, int value) : XP_x(Xspawn), XP_y(Yspawn), XP_value (value) {};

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

/*bool XP::check_collision (int playerX, int playerY, int playerWidth, int playerHeight) {

    //hitbox av XP
    int xpLeft = XP_x;
    int xpRight = XP_x + XP_width;
    int xpTop = XP_y + XP_height;
    int xpBottom = XP_y;

    //hitbox av spelaren
    int playerLeft = playerX;
    int playerRight = playerX + playerWidth;
    int playerTop = playerY + playerHeight;
    int playerBottom = playerY;

    //kolla kollision
    if (xpLeft <= playerRight &&
        xpRight >= playerLeft &&
        xpBottom <= playerTop &&
        xpTop >= playerBottom) {

        return true;

    }

    return false;
};*/

void XP::grow_XP (Player& player, int XP_points) {
    XP_points = (XP_value);
    player.increase_xp(XP_points); //ökar spelarens XP med en funktion från player klassen.
};

#ifndef XP_H
#define XP_H

#include "Player.h"

class XP : public Dynamic {

public:
    XP(int Xspawn, int Yspawn, int value, sf::Vector2f spawn_pos = sf::Vector2f(0, 0));

    void move_to_player (int playerX, int playerY);
    void grow_XP (Player& player, int XP_points);

    bool check_collision (int playerX, int playerY, int playerWidth, int playerHeight);
    void collision(Element* const other) override;
    void update();
private:
    int XP_x;
    int XP_y;
    int XP_value;
};
#endif
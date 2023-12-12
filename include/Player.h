#ifndef PLAYER_H
#define PLAYER_H

// ===============================
#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>
// ===============================
#include "Dynamic.h"

class Player : public Dynamic
{
public:
    Player(sf::Vector2f spawn_pos = sf::Vector2f(0, 0), int health = 3, float speed = 1.0f, int pickup_radius = 100);
    void handle(); // oklart
    void update(); // oklart
    void increase_xp(int d_xp);
    void collision(Element* const other) override;
    void render(sf::RenderWindow& window) override;
    void level_up();
    void upgrade_pickup_radius();
    void upgrade_speed();

    bool shoot_projectile();

    float projectile_speed();
    
    int get_player_level() override;
    int xp_collected_this_level(); //Used for xp bar
    int xp_needed();
    int get_projectile_state() const;
    int get_xp() const;
    int get_pickup_radius() const;

private:
    sf::FloatRect w_rect;
    sf::Vector2f vel;
    int pickup_radius;
    int collected_xp = 0;
    int level;
    int texture_id;
    bool is_moving;
    bool moving_left;

    int projectile_state;

    
    sf::Clock clock;
    sf::IntRect textures[7];
    sf::Sprite hearts[3];
    sf::Clock shoot_counter;

    int current_level{1};

};

#endif
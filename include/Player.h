#ifndef PLAYER_H
#define PLAYER_H

// ===============================
#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>
#include "Settings.h"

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
    

    bool shoot_projectile();

    float get_projectile_speed();
    
    int get_player_level() override;
    int xp_collected_this_level(); //Used for xp bar
    int xp_needed();
    int get_projectile_state() const;
    int get_xp() const;
    int get_pickup_radius() const;
    float get_attack_speed() const;
   
    void level_up();
    void upgrade_pickup_radius();
    void upgrade_speed();
    void upgrade_projectile_speed();
    void upgrade_attack_speed();
    void upgrade_projectile_state();

private:
    sf::FloatRect w_rect;
    sf::Vector2f vel;
    int pickup_radius;
    int collected_xp = 0;
    int level;
    int texture_id;
    bool is_moving;
    bool moving_left;

    float projectile_speed{FLOAT_SETTINGS["proj_speed"]};
    int projectile_state{1};
    float attack_speed{1};

    
    sf::Clock clock;
    sf::IntRect textures[7];
    sf::Sprite hearts[3];
    sf::Clock shoot_counter;

    int current_level{1};

};

#endif
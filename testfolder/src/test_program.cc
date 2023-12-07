#include "catch.hpp"
#include "Dynamic.h"
#include "Element.h"
#include "Enemy.h"
#include "Game.h"
#include "Menu.h"
#include "Obstacle.h"
#include "Player.h"
#include "Projectile.h"
#include "Runner.h"
#include "Settings.h"
#include "Shooter.h"
#include "SoundManager.h"
#include "State.h"
#include "Static.h"
#include "TextureManager.h"
#include "Xp.h"
#include <iostream>
#include <sstream>

#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>
using namespace std;

TEST_CASE ("Constructors")
{
	
SECTION ("Player specific functions")
{
	Player* player_pointer = new Player(sf::Vector2f(INT_SETTINGS["window_width"]/2, INT_SETTINGS["window_height"]/2), INT_SETTINGS["player_health"], FLOAT_SETTINGS["player_speed"], INT_SETTINGS["player_pickup_radius"]);
	CHECK( player_pointer->get_xp()   == 0  );
	player_pointer->increase_xp(1);
	CHECK( player_pointer->get_xp()   == 1  );
}

SECTION ("Element specific functions")
{
	Player* player_pointer = new Player(sf::Vector2f(INT_SETTINGS["window_width"]/2, INT_SETTINGS["window_height"]/2), INT_SETTINGS["player_health"], FLOAT_SETTINGS["player_speed"], INT_SETTINGS["player_pickup_radius"]);
	Player* player_pointer1 = new Player(sf::Vector2f(1,1), INT_SETTINGS["player_health"], FLOAT_SETTINGS["player_speed"], INT_SETTINGS["player_pickup_radius"]);
	Player* player_pointer2 = new Player(sf::Vector2f(2,1), INT_SETTINGS["player_health"], FLOAT_SETTINGS["player_speed"], INT_SETTINGS["player_pickup_radius"]);
	Player* player_pointer3 = new Player(sf::Vector2f(400,1), INT_SETTINGS["player_health"], FLOAT_SETTINGS["player_speed"], INT_SETTINGS["player_pickup_radius"]);

    CHECK( player_pointer->get_pos()   == sf::Vector2f(INT_SETTINGS["window_width"]/2, INT_SETTINGS["window_height"]/2)  );
	CHECK( player_pointer->get_index()   == 0);
	CHECK(static_cast<int>(player_pointer1->calculate_direction(player_pointer1->get_pos(), player_pointer2->get_pos()).x) == 1);  
	CHECK(static_cast<int>(player_pointer1->calculate_direction(player_pointer1->get_pos(), player_pointer2->get_pos()).y) == 0);     
	CHECK( player_pointer1->collides(player_pointer2) == true);
	CHECK( player_pointer1->collides(player_pointer3) == false);
	CHECK(player_pointer1->get_bounds() != player_pointer2->get_bounds());
	CHECK(player_pointer1->get_bounds() == player_pointer1->get_bounds());

}
SECTION ("Player collision")
{
	int enemy_hp = INT_SETTINGS["runner_hp"];
	float enemy_speed = FLOAT_SETTINGS["runner_speed"];
	Player* player_pointer = new Player(sf::Vector2f(INT_SETTINGS["window_width"]/2, INT_SETTINGS["window_height"]/2), INT_SETTINGS["player_health"], FLOAT_SETTINGS["player_speed"], INT_SETTINGS["player_pickup_radius"]);
	Player* player_pointer1 = new Player(sf::Vector2f(INT_SETTINGS["window_width"]/2, INT_SETTINGS["window_height"]/2), INT_SETTINGS["player_health"], FLOAT_SETTINGS["player_speed"], INT_SETTINGS["player_pickup_radius"]);

	Runner* runner_pointer = new Runner(sf::Vector2f(INT_SETTINGS["window_width"]/2, INT_SETTINGS["window_height"]/2), enemy_hp, enemy_speed);
	
	CHECK( player_pointer->collides(runner_pointer) == true);
	CHECK( player_pointer->get_health() == 0 );
	player_pointer->collision(runner_pointer);
	CHECK( player_pointer->get_health() == -1 );

	player_pointer1->update();
	CHECK( player_pointer1->is_removed() == false); //player hp är 0? Borde den inte bli INT_STTINGS playerhealth?


}


}




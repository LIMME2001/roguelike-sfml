#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include "State.h"
#include <stack>
#include <vector>
#include "Element.h"
#include <SFML/Audio.hpp>
#include "Player.h"

struct Upgrades{std::string name; std::string description; int index; int button_index;};

class Game : public State
{
public:
	Game();
	~Game();
	void handle(sf::Event& event, std::stack<State*>& states, sf::RenderWindow& window) override;
	void update(sf::RenderWindow& window) override;
	void render(sf::RenderWindow& window) override;

	void load_new_game();
	void spawn_runner(Element* player_pointer);
	void spawn_shooter(Element* player_pointer);
	void spawn_sprinter(Element* player_pointer);

	int getPlayerLevel();
	bool check_spawn_enemy();
	void initialize_upgrade_state();
	void reset_after_upgrade();
	void get_upgrade(int button_i);
	void update_upgrade_buttons();
	void initialize_upgrades();
	void handle_upgrade_state(sf::Event& event, sf::RenderWindow& window);
	void update_upgrade_state();
	void render_upgrade_state(sf::RenderWindow& window);
	void update_xp_bar();
	float update_time_text();

private:
	float time_alive;
	bool running;
	bool game_over;
	sf::Text game_text;
	sf::Text time_text;
	sf::Text xp_text;
	sf::Font game_font;
	sf::Clock gametime;
	std::vector<Element*> elements;
	sf::Music game_music;
	sf::Sprite background;
	int level;
	sf::RectangleShape xp_bar[3];
	bool upgrade_state;
	sf::Text upgrade_text[15];
	sf::RectangleShape upgrade_button[3];
	float upgrade_time;
	int text_height;
	sf::RectangleShape bg;
	sf::Sprite upgrade_icon[6];
	Upgrades upgrades[6];
	int number_of_upgrades;
};

#endif
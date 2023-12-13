#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include "Game.h"
#include "Menu.h"
#include "Element.h"
#include "Player.h"
#include "Runner.h"
#include "Shooter.h"
#include "Sprinter.h"
#include "Obstacle.h"
#include "Projectile.h"
#include "Settings.h"
#include "Xp.h"
#include "Explosion.h"
#include "SoundManager.h"
#include "TextureManager.h"
#include <SFML/Audio.hpp>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <random>

Game::Game() : State(), time_alive{}, running{true}, game_over{false}, game_text{}, elements{}, xp_bar{}, upgrade_state{false}, upgrade_time{0}, bg(sf::Vector2f(INT_SETTINGS["window_width"], INT_SETTINGS["window_height"])), number_of_upgrades{6}
{
	// Set background texture
	background.setTexture(TextureManager::load(STRING_SETTINGS["game_bg"]));
	background.setScale(INT_SETTINGS["window_width"] / background.getLocalBounds().width, INT_SETTINGS["window_height"] / background.getLocalBounds().height);

	// Spawn player
	elements.push_back(new Player(sf::Vector2f(INT_SETTINGS["window_width"] / 2, INT_SETTINGS["window_height"] / 2), INT_SETTINGS["player_health"], FLOAT_SETTINGS["player_speed"], INT_SETTINGS["player_pickup_radius"]));

	// Spawn obstacles from file
	load_new_game();

	// Load sounds
	SoundManager::load(STRING_SETTINGS["enemy_death_sound"]);
	SoundManager::load(STRING_SETTINGS["xp_pick_up_sound"]);
	SoundManager::load(STRING_SETTINGS["gunshot_sound"]);
	SoundManager::load(STRING_SETTINGS["gameover_sound"]);
	SoundManager::load(STRING_SETTINGS["level_up_sound"]);
	// Load and play music
	game_music.openFromFile(STRING_SETTINGS["game_music"]);
	game_music.setLoop(true);
	game_music.play();

	// Setup texts
	// Pause text
	setup_text(game_font, game_text, sf::Color::Yellow, "Paused, escape to continue!", 50);
	update_text(game_text, game_text.getString(), "center", sf::Vector2f(INT_SETTINGS["window_width"] / 2, INT_SETTINGS["window_height"] / 2));

	// Time text
	setup_text(game_font, time_text, sf::Color::Yellow, "0.01s", 50);

	// XP bar
	sf::FloatRect text_rect{time_text.getGlobalBounds()};
	int outline_thickness{5};
	add_button(xp_bar[0], sf::Vector2f(INT_SETTINGS["window_width"] / 5, text_rect.height - outline_thickness * 2), "topright", sf::Vector2f(INT_SETTINGS["window_width"] - outline_thickness * 3, outline_thickness * 3), sf::Color::Yellow, outline_thickness, sf::Color::Transparent);
	add_button(xp_bar[1], sf::Vector2f(INT_SETTINGS["window_width"] / 5, text_rect.height - outline_thickness * 2), "topright", sf::Vector2f(INT_SETTINGS["window_width"] - outline_thickness * 3, outline_thickness * 3), sf::Color::Transparent, 0, sf::Color::Black);
	add_button(xp_bar[2], sf::Vector2f(1, text_rect.height - outline_thickness * 2), "topleft", sf::Vector2f(xp_bar[1].getGlobalBounds().left, xp_bar[1].getGlobalBounds().top), sf::Color::Transparent, 0, sf::Color{160, 160, 40});

	// XP text
	setup_text(game_font, xp_text, sf::Color::Yellow, "LV 0", 40);

	initialize_upgrade_state();
}

Game::~Game()
{
	game_music.stop();
	for (Element* elem : elements)
	{
		delete elem;
	}
	elements.clear();
}

//Initialize everything found in the upgrade state
void Game::initialize_upgrade_state()
{
	std::string chars[9] = {"L", "e", "v", "e", "l", " ", "U", "p", "!"};
	sf::Text temp_text{};
	int distance{5};

	//Setup a temporary "Level Up!" text which is the baseline for the animated characters
	setup_menu_text(game_font, temp_text, sf::Color::Yellow, "Level Up!", INT_SETTINGS["window_height"] / 7, "center", sf::Vector2f(INT_SETTINGS["window_width"] / 2, INT_SETTINGS["window_height"] / 5));
	sf::FloatRect text_rect{temp_text.getGlobalBounds()};

	//Setup the "Level Up!" characters
	setup_menu_text(game_font, upgrade_text[0], sf::Color::Yellow, chars[0], INT_SETTINGS["window_height"] / 7, "topleft", sf::Vector2f(text_rect.left, text_rect.top));
	for (int i = 1; i < 9; i++)
	{
		if (i == 4 || i == 7) {distance = 10;}
		setup_menu_text(game_font, upgrade_text[i], sf::Color::Yellow, chars[i], INT_SETTINGS["window_height"] / 7, "topleft", sf::Vector2f(upgrade_text[i - 1].getGlobalBounds().left + upgrade_text[i - 1].getGlobalBounds().width + distance, upgrade_text[i - 1].getGlobalBounds().top));
		distance = 5;
	}
	text_height = upgrade_text[0].getGlobalBounds().top;

	//Set the parameters for all the upgrade buttons
	add_button(upgrade_button[0], sf::Vector2f(INT_SETTINGS["window_width"] / 1.5f, INT_SETTINGS["window_width"] / 12), "top", sf::Vector2f(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height + 80), sf::Color::Yellow, 10, sf::Color{0, 0, 0, 200});
	text_rect = upgrade_button[0].getGlobalBounds();
	setup_menu_text(game_font, upgrade_text[9], sf::Color::Yellow, "WD-40", INT_SETTINGS["window_height"] / 20, "topleft", sf::Vector2f(text_rect.left + text_rect.width / 7, text_rect.top + 20));
	setup_menu_text(game_font, upgrade_text[10], sf::Color::Yellow, "Increases the speed of the player.", INT_SETTINGS["window_height"] / 30, "left", sf::Vector2f(text_rect.left + text_rect.width / 7, text_rect.top + 3 * (text_rect.height - 20) / 4));

	add_button(upgrade_button[1], sf::Vector2f(INT_SETTINGS["window_width"] / 1.5f, INT_SETTINGS["window_width"] / 12), "top", sf::Vector2f(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height + 20), sf::Color::Yellow, 10, sf::Color{0, 0, 0, 200});
	text_rect = upgrade_button[1].getGlobalBounds();
	setup_menu_text(game_font, upgrade_text[11], sf::Color::Yellow, "Magnet", INT_SETTINGS["window_height"] / 20, "topleft", sf::Vector2f(text_rect.left + text_rect.width / 7, text_rect.top + 20));
	setup_menu_text(game_font, upgrade_text[12], sf::Color::Yellow, "Increases XP pick-up radius.", INT_SETTINGS["window_height"] / 30, "left", sf::Vector2f(text_rect.left + text_rect.width / 7, text_rect.top + 3 * (text_rect.height - 20) / 4));

	add_button(upgrade_button[2], sf::Vector2f(INT_SETTINGS["window_width"] / 1.5f, INT_SETTINGS["window_width"] / 12), "top", sf::Vector2f(text_rect.left + text_rect.width / 2.0f, text_rect.top  + text_rect.height + 20), sf::Color::Yellow, 10, sf::Color{0, 0, 0, 200});
	text_rect = upgrade_button[2].getGlobalBounds();
	setup_menu_text(game_font, upgrade_text[13], sf::Color::Yellow, "First Aid", INT_SETTINGS["window_height"] / 20, "topleft", sf::Vector2f(text_rect.left + text_rect.width / 7, text_rect.top + 20));
	setup_menu_text(game_font, upgrade_text[14], sf::Color::Yellow, "Get one heart back.", INT_SETTINGS["window_height"] / 30, "left", sf::Vector2f(text_rect.left + text_rect.width / 7, text_rect.top + 3 * (text_rect.height - 20) / 4));

	initialize_upgrades();
}

//Initialize all the upgrades that can be found in the upgrade menu
void Game::initialize_upgrades()
{
	sf::FloatRect text_rect;

	//Load images for the upgrade icons
	upgrade_icon[0].setTexture(TextureManager::load("resources/images/upgrades/WD40.png"));
	upgrade_icon[1].setTexture(TextureManager::load("resources/images/upgrades/magnet.png"));
	upgrade_icon[2].setTexture(TextureManager::load("resources/images/upgrades/firstaid.png"));
	upgrade_icon[3].setTexture(TextureManager::load("resources/images/upgrades/moreguns.png"));
	upgrade_icon[4].setTexture(TextureManager::load("resources/images/upgrades/fasterbullets.png"));
	upgrade_icon[5].setTexture(TextureManager::load("resources/images/upgrades/rapidfire.png"));

	for (int i = 0; i < number_of_upgrades; i++)
	{
		upgrade_icon[i].setOrigin(0, 0);
		text_rect = upgrade_button[i].getGlobalBounds();
		upgrade_icon[i].setScale((text_rect.height - 40) / upgrade_icon[i].getLocalBounds().width, (text_rect.height - 40) / upgrade_icon[i].getLocalBounds().width);
		upgrade_icon[i].setPosition(INT_SETTINGS["window_width"] * 2, INT_SETTINGS["window_height"] * 2);
	}

	//Determine the possible upgrades
	upgrades[0] = {"WD-40", "Increase the speed of the player.", 0, 0};
	upgrades[1]	= {"Magnet", "Increase XP pick-up radius.", 1, 1};
	upgrades[2]	= {"First Aid", "Get one heart back.", 2, 2};
	upgrades[3]	= {"More Guns", "Add one more bullet to every pull of the trigger", 3, -1};
	upgrades[4]	= {"Faster Bullets", "Increase the bullet speed", 4, -1};
	upgrades[5]	= {"Rapid Fire", "Increase the fire rate", 5, -1};
}

// Reads file with obstacles and adds them to the game
void Game::load_new_game()
{
	std::vector<std::string> row;
	std::string line, word;
	std::fstream file (STRING_SETTINGS["new_game_spawn_file"]); // Read as "object","x-pos","y-pos"
	while (getline(file, line))
	{
		row.clear();
		std::stringstream str(line);
		if (line.at(0) == '#' || line.length() == 0) continue;

		while (getline(str, word, ','))
			row.push_back(word);
		if (row[0] == "obstacle")
		{
			elements.push_back(new Obstacle(sf::Vector2f(stoi(row[1]), stoi(row[2]))));
		}
	}
}

// Returns true if an enemy should spawn
bool Game::check_spawn_enemy()
{
	int minspawnfrequency {20};
	int maxspawnfrequency {300};

	Element* temp_element = elements.front();
	Player* temp_player = dynamic_cast<Player*>(temp_element);

	int playerLevel = temp_player -> get_player_level();

	int spawnfrequency = std::min(minspawnfrequency + (playerLevel * 30), maxspawnfrequency);
	int randomNum = rand() % 20000;

	if (randomNum < spawnfrequency) {
		return true;
	}
	return false;
}

void Game::spawn_runner(Element* player_pointer) {
	int side = std::rand() / (( RAND_MAX + 1u ) / 4 ); // Random side 0-3
	Element* temp_runner;

	int enemy_hp = INT_SETTINGS["runner_hp"];
	int enemy_size = INT_SETTINGS["runner_size"];
	float enemy_speed = FLOAT_SETTINGS["runner_speed"];

	float rand_x_pos = rand() % INT_SETTINGS["window_width"];
	float rand_y_pos = rand() % INT_SETTINGS["window_height"];

	if (side == 0) // Left side
		temp_runner = new Runner(sf::Vector2f(0 - enemy_size, rand_y_pos), enemy_hp, enemy_speed);
	else if (side == 1) // Right side
		temp_runner = new Runner(sf::Vector2f(INT_SETTINGS["window_width"] + enemy_size, rand_y_pos), enemy_hp, enemy_speed);
	else if (side == 2) // Top side
		temp_runner = new Runner(sf::Vector2f(rand_x_pos, 0 - enemy_size), enemy_hp, enemy_speed);
	else // Bottom side
		temp_runner = new Runner(sf::Vector2f(rand_x_pos, INT_SETTINGS["window_height"] + enemy_size), enemy_hp, enemy_speed);

	elements.push_back(temp_runner);
	temp_runner->player_pointer = player_pointer;
}

void Game::spawn_shooter(Element* player_pointer) {
	int side = std::rand() / (( RAND_MAX + 1u ) / 4 ); // Random side 0-3
	Element* temp_shooter;

	int enemy_hp = INT_SETTINGS["shooter_hp"];
	int enemy_size = INT_SETTINGS["shooter_size"];
	int move_radius = INT_SETTINGS["move_radius"];
	float enemy_speed = FLOAT_SETTINGS["shooter_speed"];


	float rand_x_pos = rand() % INT_SETTINGS["window_width"];
	float rand_y_pos = rand() % INT_SETTINGS["window_height"];

	if (side == 0) // Left side
		temp_shooter = new Shooter(sf::Vector2f(0 - enemy_size, rand_y_pos), enemy_hp, enemy_speed, move_radius);
	else if (side == 1) // Right side
		temp_shooter = new Shooter(sf::Vector2f(INT_SETTINGS["window_width"] + enemy_size, rand_y_pos), enemy_hp, enemy_speed, move_radius);
	else if (side == 2) // Top side
		temp_shooter = new Shooter(sf::Vector2f(rand_x_pos, 0 - enemy_size), enemy_hp, enemy_speed, move_radius);
	else // Bottom side
		temp_shooter = new Shooter(sf::Vector2f(rand_x_pos, INT_SETTINGS["window_height"] + enemy_size), enemy_hp, enemy_speed, move_radius);

	elements.push_back(temp_shooter);
	temp_shooter->player_pointer = player_pointer;
}

void Game::spawn_sprinter(Element* player_pointer) {
	int side = std::rand() / (( RAND_MAX + 1u ) / 4 ); // Random side 0-3
	Element* temp_sprinter;

	int enemy_hp = INT_SETTINGS["sprinter_hp"];
	int enemy_size = INT_SETTINGS["sprinter_size"];
	float enemy_speed = FLOAT_SETTINGS["sprinter_speed"];

	float rand_x_pos = rand() % INT_SETTINGS["window_width"];
	float rand_y_pos = rand() % INT_SETTINGS["window_height"];

	if (side == 0) // Left side
		temp_sprinter = new Sprinter(sf::Vector2f(0 - enemy_size, rand_y_pos), enemy_hp, enemy_speed);
	else if (side == 1) // Right side
		temp_sprinter = new Sprinter(sf::Vector2f(INT_SETTINGS["window_width"] + enemy_size, rand_y_pos), enemy_hp, enemy_speed);
	else if (side == 2) // Top side
		temp_sprinter = new Sprinter(sf::Vector2f(rand_x_pos, 0 - enemy_size), enemy_hp, enemy_speed);
	else // Bottom side
		temp_sprinter = new Sprinter(sf::Vector2f(rand_x_pos, INT_SETTINGS["window_height"] + enemy_size), enemy_hp, enemy_speed);

	elements.push_back(temp_sprinter);
	temp_sprinter->player_pointer = player_pointer;
}

void Game::handle(sf::Event& event, std::stack<State * > & states, sf::RenderWindow& window)
{
	// Close window
	if (event.type == sf::Event::Closed)
	{
		removed = true;
		game_music.stop();
		window.close();
	}

	//Handle upgrade
	handle_upgrade_state(event, window);

	if (event.type == sf::Event::KeyPressed)
	{
		// Toggle upgrades with 'U'
		if (event.key.code == sf::Keyboard::U)
		{
			upgrade_state = !upgrade_state;
			game_music.setVolume(100);
			gametime.restart();
		}

		// We pressed escape when not in upgrade state
		if (event.key.code == sf::Keyboard::Escape && !upgrade_state)
		{
			gametime.restart();
			running = !running;
			if (running) game_music.play();
			else game_music.pause();

			if (game_over)
			{
				game_music.stop();
				removed = true;
			}
		}
	}
}

void Game::handle_upgrade_state(sf::Event& event, sf::RenderWindow& window)
{
	if (game_over != true && level != elements.front()->get_player_level())
	{
		level = elements.front()->get_player_level();
		if (level > 1)
		{
			update_upgrade_buttons();
			upgrade_state = true;
			upgrade_time = 0;
			game_music.setVolume(30);
			bg.setFillColor(sf::Color(0, 0, 0, 30));
			SoundManager::play(STRING_SETTINGS["level_up_sound"]);
		}
	}

	if (upgrade_state && upgrade_time > 1.5)
	{

		if (event.type == sf::Event::MouseButtonPressed)
		{
			sf::Vector2f mouse_pos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));

			if (upgrade_button[0].getGlobalBounds().contains(mouse_pos))
			{
				get_upgrade(0);
			}
			if (upgrade_button[1].getGlobalBounds().contains(mouse_pos))
			{
				get_upgrade(1);
			}
			if (upgrade_button[2].getGlobalBounds().contains(mouse_pos))
			{
				get_upgrade(2);
			}
		}
	}
}

//reset the timer, volume and upgrade_state
void Game::reset_after_upgrade()
{
	upgrade_state = false;
	game_music.setVolume(100);
	gametime.restart();
}

//Get the upgrade which button has been pressed if possible
void Game::get_upgrade(int button_i)
{
	bool reset{true};
	for (int i{0}; i < number_of_upgrades; i++)
	{
		if (upgrades[i].button_index == button_i)
		{
			reset = true;
			if (upgrades[i].name == "WD-40")
			{
				static_cast<Player*>(elements.front()) -> upgrade_speed();
			}
			else if (upgrades[i].name == "Magnet")
			{
				static_cast<Player*>(elements.front()) -> upgrade_pickup_radius();
			}
			else if (upgrades[i].name == "First Aid")
			{
				reset = false;
				if (static_cast<Player*>(elements.front()) -> get_health() < 3)
				{
					static_cast<Player*>(elements.front()) ->update_health(1);
					reset = true;
				}
			}
			else if (upgrades[i].name == "More Guns")
			{
				reset = false;
				if (static_cast<Player*>(elements.front()) -> get_projectile_state() < 3)
				{
					static_cast<Player*>(elements.front()) -> upgrade_projectile_state();
					reset = true;
				}
			}
			else if (upgrades[i].name == "Faster Bullets")
			{
				static_cast<Player*>(elements.front()) -> upgrade_projectile_speed();
			}
			else if (upgrades[i].name == "Rapid Fire")
			{
				static_cast<Player*>(elements.front()) -> upgrade_attack_speed();
			}
			if (reset)
			{
				reset_after_upgrade();
			}
		}
	}
}

//Randomize the upgrades which will be avalible in each upgrade button.
void Game::update_upgrade_buttons()
{
	int index_array[number_of_upgrades];
	sf::FloatRect text_rect;

	//Reset the upgrades shown and create an array with all the upgrade indexes
	for (int i{0}; i < number_of_upgrades; ++i)
	{
		upgrade_icon[i].setPosition(INT_SETTINGS["window_width"] * 2, INT_SETTINGS["window_height"] * 2);
		upgrades[i].button_index = -1;
		index_array[i] = i;
	}

	//Randomize the position of upgrade indexes in the index_array
	size_t array_size = sizeof(index_array) / sizeof(index_array[0]);
	std::random_device rd;
	std::mt19937 gen(rd());
	std::shuffle(index_array, index_array + array_size, gen);

	//Update which random upgrades will be showed on each button
	upgrades[index_array[0]].button_index = 0;
	upgrades[index_array[1]].button_index = 1;
	upgrades[index_array[2]].button_index = 2;

	//Update the strings and pictures in the upgrade buttons
	upgrade_text[9].setString(upgrades[index_array[0]].name);
	upgrade_text[10].setString(upgrades[index_array[0]].description);

	upgrade_text[11].setString(upgrades[index_array[1]].name);
	upgrade_text[12].setString(upgrades[index_array[1]].description);

	upgrade_text[13].setString(upgrades[index_array[2]].name);
	upgrade_text[14].setString(upgrades[index_array[2]].description);

	for (int i = 0; i < 3; i++)
	{
		upgrade_icon[upgrades[index_array[i]].index].setOrigin(0, 0);
		text_rect = upgrade_button[i].getGlobalBounds();
		upgrade_icon[upgrades[index_array[i]].index].setScale((text_rect.height - 40) / upgrade_icon[upgrades[index_array[i]].index].getLocalBounds().width, (text_rect.height - 40) / upgrade_icon[upgrades[index_array[i]].index].getLocalBounds().width);
		upgrade_icon[upgrades[index_array[i]].index].setPosition(text_rect.left + 20, text_rect.top + 20);
	}
}

void Game::update(sf::RenderWindow& window)
{
	if (running && !game_over && !upgrade_state) {
		// Spawn enemies
		if (check_spawn_enemy()) spawn_runner(elements.front()); // Spawn rate 1
		if (std::rand() % 2 == 0)
			if (check_spawn_enemy()) spawn_shooter(elements.front()); // Spawn rate 1/2
		if (std::rand() % 2 == 0)
			if (check_spawn_enemy()) spawn_sprinter(elements.front()); // Spawn rate 1/2

		// Shoot if player holds left mouse button and can shoot
		if ( sf::Mouse::isButtonPressed( sf::Mouse::Left )) {
			if ( static_cast<Player*>(elements.front()) -> shoot_projectile() ) {
				// Spawn new projectile if conditions met
				SoundManager::play(STRING_SETTINGS["gunshot_sound"]);
				sf::Vector2f mouse_vector = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));

				sf::Vector2f double_vector1 = sf::Vector2f(mouse_vector.x + 15, mouse_vector.y + 15);
				sf::Vector2f double_vector2 = sf::Vector2f(mouse_vector.x - 15, mouse_vector.y - 15);
				float projectile_speed = static_cast<Player*>(elements.front()) -> get_projectile_speed();
				if ( static_cast<Player*>(elements.front()) -> get_projectile_state() == 2 ) {
					elements.push_back(new Projectile(elements.front()->get_pos(), double_vector1, INT_SETTINGS["proj_hp"], projectile_speed, true));
					elements.push_back(new Projectile(elements.front()->get_pos(), double_vector2, INT_SETTINGS["proj_hp"], projectile_speed, true));
				}
				else if ( static_cast<Player*>(elements.front()) -> get_projectile_state() == 3 ) {
					elements.push_back(new Projectile(elements.front()->get_pos(), double_vector1, INT_SETTINGS["proj_hp"], projectile_speed, true));
					elements.push_back(new Projectile(elements.front()->get_pos(), double_vector2, INT_SETTINGS["proj_hp"], projectile_speed, true));
					elements.push_back(new Projectile(elements.front()->get_pos(), mouse_vector, INT_SETTINGS["proj_hp"], projectile_speed, true));
				}
				else {
					elements.push_back(new Projectile(elements.front()->get_pos(), mouse_vector, INT_SETTINGS["proj_hp"], projectile_speed, true));
				}
			}
		}

		// Update each element
		sf::Vector2f player_coords = elements.front()->get_pos();
		for (Element* element : elements)
		{
			//element->set_player_coords(player_coords);
			element->dir = element->calculate_direction(element->get_pos(), player_coords);

			// Shooter shoot projectile
			if (element -> get_index() == 2)
			{
				if ( static_cast<Shooter*>(element) -> shoot_projectile() )
				{
					elements.push_back(new Projectile(element -> get_pos(), player_coords, INT_SETTINGS["proj_hp"], FLOAT_SETTINGS["proj_speed"], false));
				}
			}
			element->update();
		}

		// Handle collisions
		for (unsigned i{0}; i < elements.size(); ++i)
		{
			for (unsigned j{i + 1}; j < elements.size(); ++j)
			{
				if (elements.at(i)->collides(elements.at(j)))
				{
					elements.at(i)->collision(elements.at(j));
					elements.at(j)->collision(elements.at(i));

				}
			}
		}

		float t = update_time_text();
		update_xp_bar();

		game_over = elements.front()->is_removed();
		if (game_over) {
			game_music.pause();

			// Save to file
			std::vector<std::vector<std::string>> data;
			std::vector<std::string> row;
			std::string line, word, username;
			std::fstream readfile;
			bool done = false;
			readfile.open (STRING_SETTINGS["leaderboard_file"]);

			while (getline(readfile, line))
			{
				if (line.at(0) == '#')
				{
					username = line;
					data.push_back({line});
				}
				else if (line.length() == 0) {}
				else
				{
					row.clear();
					std::stringstream str(line);

					while (getline(str, word, ','))
						row.push_back(word);
					if ((stof(row[1]) < t) && !done)
					{
						done = true;
						data.push_back({username.erase(0, 1), std::to_string(t).substr(0, std::to_string(t).size() - 4)});
					}
					data.push_back(row);
				}
			}
			if (!done)
			{
				done = true;
				data.push_back({username.erase(0, 1), std::to_string(t).substr(0, std::to_string(t).size() - 4)});
			}
			readfile.close();
			std::ofstream output;
			output.open (STRING_SETTINGS["leaderboard_file"]);
			for (unsigned long int i = 0; i < data.size(); ++i)
			{
				if (data[i][0].at(0) == '#')
					output << username.insert(0, 1, '#') << std::endl;
				else
					output << data[i][0] << "," << data[i][1] << std::endl;
			}
			output.close();
		}

		// Remove objects
		for (unsigned i {0}; i < elements.size();) {
			if (elements.at(i) -> is_removed()) {
				if (elements.at(i) -> get_index() == 1 || elements.at(i) -> get_index() == 2 || elements.at(i) -> get_index() == 3 )
				{
					// Create XP
					Element* temp_xp = new XP(elements.at(i)->get_pos(), 1, FLOAT_SETTINGS["xp_speed"], INT_SETTINGS["xp_value"]);
					elements.push_back(temp_xp);
					temp_xp->player_pointer = elements.front();

					// Kill animation for enemies
					bool machine {}; // Enemy type

					if (elements.at(i) -> get_index() != 3) { machine = true; }
					else { machine = false;  }

					elements.push_back( new Explosion(elements.at(i) -> get_pos(), machine) );
				}
				std::swap(elements.at(i), elements.back());
				delete elements.back();
				elements.pop_back();
			}
			else {
				++i;
			}
		}
	}
	//Update State
	if (upgrade_state)
	{
		update_upgrade_state();
	}
}

//Update the Xp bar and Lvl text
void Game::update_xp_bar()
{
	// Update Lvl text
	std::string xp_string = "LV " + std::to_string(dynamic_cast<Player*>(elements.front())->get_player_level());
	update_text(xp_text, xp_string, "topright", sf::Vector2f(INT_SETTINGS["window_width"] - xp_bar[0].getOutlineThickness() * 3, xp_bar[0].getGlobalBounds().height + 5));

	// Update xp bar
	sf::FloatRect bar_rect{xp_bar[1].getGlobalBounds()};
	update_button(xp_bar[2], sf::Vector2f(bar_rect.width * (dynamic_cast<Player*>(elements.front())->xp_collected_this_level()) / (dynamic_cast<Player*>(elements.front())->xp_needed()), bar_rect.height), "topleft", sf::Vector2f(bar_rect.left, bar_rect.top));
}

float Game::update_time_text()
{
	// Update time text
	time_alive += gametime.restart().asSeconds();
	float t = std::ceil(time_alive * 100) / 100;
	std::stringstream stream;
	stream << std::fixed << std::setprecision(2) << t;

	std::string time_string = stream.str() + "s";
	update_text(time_text, time_string, "top", sf::Vector2f(INT_SETTINGS["window_width"] / 2, 0));

	return t;
}

//Update animation for text and background for upgrade state
void Game::update_upgrade_state()
{
	//update upgrade text
	sf::FloatRect text_rect{};
	for (int i = 0; i < 9; i++)
	{
		text_rect = upgrade_text[i].getGlobalBounds();
		upgrade_text[i].setPosition(text_rect.left, text_height + 60 * std::sin(upgrade_time + i * 15 * 3.14159 / 180));
	}
	upgrade_time += 0.05;

	//update background color
	sf::Color current_color = bg.getFillColor();
	int color_shift_speed = 1;
	current_color.r = static_cast<sf::Uint8>((std::sin(color_shift_speed * upgrade_time) + 1) * 127.5);
	current_color.g = static_cast<sf::Uint8>((std::sin(color_shift_speed * upgrade_time + 2) + 1) * 127.5);
	current_color.b = static_cast<sf::Uint8>((std::sin(color_shift_speed * upgrade_time + 4) + 1) * 127.5);
	bg.setFillColor(current_color);
}

void Game::render_upgrade_state(sf::RenderWindow& window)
{
	window.draw(bg);
	for (sf::RectangleShape upgrade_b : upgrade_button)
	{
		window.draw(upgrade_b);
	}
	for (sf::Text upgrade_t : upgrade_text)
	{
		window.draw(upgrade_t);
	}
	for (sf::Sprite upgrade_i : upgrade_icon)
	{
		window.draw(upgrade_i);
	}
}

void Game::render(sf::RenderWindow& window)
{
	// Clear screen
	window.clear();
	window.draw(background);

	// Draw elements
	for (Element* element : elements)
	{
		element->render(window);
	}

	// Draw time and xp
	window.draw(time_text);
	window.draw(xp_text);
	window.draw(xp_bar[1]);
	window.draw(xp_bar[2]);
	window.draw(xp_bar[0]);

	// If we have paused
	if (!running && !game_over && !upgrade_state)
	{
		bg.setFillColor(sf::Color(0, 0, 0, 100));
		window.draw(bg);
		window.draw(game_text);
	}

	// If in upgrade state
	if (running && !game_over && upgrade_state)
	{
		render_upgrade_state(window);
	}

	// If we have lost
	else if (game_over)
	{
		bg.setFillColor(sf::Color(255, 0, 0, 150));
		window.draw(bg);

		std::string game_over_string = "Game over! Escape to return to menu!";
		update_text(game_text, game_over_string, "center", sf::Vector2f(INT_SETTINGS["window_width"] / 2, INT_SETTINGS["window_height"] / 2));
		window.draw(game_text);
	}

	// Update the window
	window.display();
}

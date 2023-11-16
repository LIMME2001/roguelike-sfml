Dynamic::Dynamic(float x_pos, float y_pos, const sf::Texture& texture,
                 int speed, int health): speed{speed}, health{health},
	Element(x_pos, y_pos, texture)
{}

// Maybe move to Element instead
void Dynamic::update()
{}

void Dynamic::move(const sf::Vector2& vel)
{}

void Dynamic::shoot_projectile(const sf::Vector2& pos, const sf::Vector2& vel)
{}

sf::Vector2 calculate_direction(sf::Vector2 start_pos, sf::Vector2 end_pos) const
{}

void Dynamic::update_health(int d_hp)
{}

int Dynamic::get_health() const
{}

bool Dynamic::is_removed() const
{}

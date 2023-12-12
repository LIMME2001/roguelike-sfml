#include "Element.h"
#include <cmath>

Element::Element(sf::Vector2f spawn_pos): removed{false}, draw_bounds{false}
{
    sprite.setPosition(spawn_pos);
    //draw_bounds = 1; // Devtool
}

int Element::get_index()
{
    return index;
}

int Element::get_player_level()
{return 0;}


sf::Vector2f Element::get_pos()
{
    return sprite.getPosition();
}

bool Element::collides(Element const* other) const
{
    return get_bounds().intersects(other->get_bounds());
}

sf::FloatRect Element::get_bounds() const
{
    return sprite.getGlobalBounds();
}

void Element::collision(Element* const other)
{
}

sf::Vector2f Element::calculate_direction(sf::Vector2f start_pos, sf::Vector2f end_pos) const
{
    sf::Vector2f dir{end_pos - start_pos};
    float length = std::sqrt(std::pow(dir.x, 2) + std::pow(dir.y, 2));
    sf::Vector2f norm_dir{dir.x / length, dir.y / length};
    return norm_dir;
}

bool Element::is_removed() const
{
    return removed;
}

void Element::render(sf::RenderWindow& window)
{
    window.draw(sprite);
    if (draw_bounds)
    {
        sf::RectangleShape bound_rect = sf::RectangleShape();
        sf::Vector2f rect_size{get_bounds().width, get_bounds().height};
        sf::Vector2f rect_pos{get_bounds().left, get_bounds().top};

        bound_rect.setSize(rect_size);
        bound_rect.setFillColor(sf::Color::Transparent);
        bound_rect.setOutlineColor(sf::Color::Red);
        bound_rect.setOutlineThickness(2);
        bound_rect.setPosition(rect_pos.x, rect_pos.y);

        window.draw(bound_rect);
    }
}

void Element::update()
{} //TODO: just a stub

void Element::handle()
{}

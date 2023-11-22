#include "Element.h"

Element::Element()
{
}

float Element::get_x_pos()
{
    return x_pos;
}

float Element::get_y_pos()
{
    return y_pos;
}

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
{}

bool Element::is_removed() const
{} //TODO: just a stub

void Element::render(sf::RenderWindow& window)
{
    window.draw(sprite);
}

void Element::update()
{} //TODO: just a stub

void Element::handle()
{}
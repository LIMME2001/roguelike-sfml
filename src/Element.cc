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

bool Element::collide(Element const* other) const
{
    //return get_bounds().intersect(other.get_bounds());
} //TODO: just a stub, need get_bounds() function.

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
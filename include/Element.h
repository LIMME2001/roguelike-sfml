#ifndef ELEMENT_H
#define ELEMENT_H

#include <SFML/Graphics.hpp>
#include <string>

class Element {
public:
    Element(sf::Vector2f spawn_pos);
    virtual ~Element() = default;

    sf::Vector2f get_pos();
    bool collides(Element const* other) const;
    sf::FloatRect get_bounds() const;
    virtual void collision(Element* const other);
    virtual void render(sf::RenderWindow& window);
    int get_index();

    virtual void update();
    virtual void handle();
    sf::Vector2f calculate_direction(sf::Vector2f start_pos, sf::Vector2f end_pos) const;

    bool is_removed() const;
    virtual int get_player_level();



    sf::Vector2f dir;
    Element* player_pointer;



protected:
    sf::Sprite sprite;
    bool removed;
    int index = 0;


private:
    bool draw_bounds;

};

#endif
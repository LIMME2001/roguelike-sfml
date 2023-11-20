#ifndef ELEMENT_H
#define ELEMENT_H

#include <SFML/Graphics.hpp>
#include <string>

class Element {
public:
    Element();
    virtual ~Element() = default;
    
    float get_x_pos();
    float get_y_pos();
    sf::Vector2f get_pos();

    bool collide(Element const* other) const; 
    //virtual void collision(Element* other) = 0;
    void render(sf::RenderWindow& window);
    //virtual sf::FloatRect get_bounds() const = 0;

    virtual void update();
    virtual void handle();

    bool is_removed() const;

protected:
    sf::Sprite sprite;
    float x_pos;
    float y_pos;

private:


};

#endif
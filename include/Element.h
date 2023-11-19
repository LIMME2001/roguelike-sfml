#ifndef ELEMENT_H
#define ELEMENT_H

#include <SFML/Graphics.hpp>
#include <string>

class Element {
public:
    virtual ~Element() = default;
    
    float get_x_pos();
    float get_y_pos();
    
    bool collide(Element const* other) const; 
    virtual void collision(Element* other) = 0;
    virtual void render() = 0;
    virtual sf::FloatRect get_bounds() const = 0;

    virtual void update();
    
    bool is_removed() const;

protected:
    sf::Sprite sprite;

private:
    float x_pos;
    float y_pos;

};

#endif
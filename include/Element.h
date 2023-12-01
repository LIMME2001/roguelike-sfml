#ifndef ELEMENT_H
#define ELEMENT_H

#include <SFML/Graphics.hpp>
#include <string>

class Element {
public:
    Element(sf::Vector2f spawn_pos);
    virtual ~Element() = default;

    float get_x_pos();
    float get_y_pos();
    sf::Vector2f get_pos();
    bool collides(Element const* other) const;
    sf::FloatRect get_bounds() const;
    virtual void collision(Element* const other);
    void render(sf::RenderWindow& window);
    //sf::Vector2f set_player_coords(sf::Vector2f player_coords);
    int get_index();

    virtual void update();
    virtual void handle();
    virtual sf::Vector2f calculate_direction(sf::Vector2f start_pos, sf::Vector2f end_pos) const;
    virtual int get_pickup_radius() const;

    bool is_removed() const;


    /*Gillar inte att denna ligger i Element. Borde ligga i Dynamic enbart.
      Alternativet som jag ser det är att göra functionen mer generell (ex check_validity eller liknane)
      så att det passar in till Static också  
    */
    virtual bool shoot_projectile();

    sf::Vector2f dir;
    Element* player_pointer;


protected:
    sf::Sprite sprite;
    float x_pos;
    float y_pos;
    bool removed;
    int index = 0;

private:
    bool draw_bounds;


};

#endif
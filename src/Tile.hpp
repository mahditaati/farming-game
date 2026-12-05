#ifndef TILE_HPP
#define TILE_HPP
#include <SFML/Graphics.hpp>

class Tile
{
private:
    sf::Sprite sprite;
    char type;
    bool walkable;
    bool plantable;

public:
    Tile(const sf::Texture &texture, float size, char t, float x, float y);

    void draw(sf::RenderWindow &window);
    char getType() const;
    bool isWalkable() const;
    bool isPlantable() const;
};
#endif

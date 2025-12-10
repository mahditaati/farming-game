#ifndef TILE_HPP
#define TILE_HPP
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;

class Tile
{
private:
    Sprite sprite;
    Texture texture;
    char type;
    bool walkable;
    bool plantable;

public:
    Tile(float size, char t, float x, float y);

    void draw(RenderWindow &window);
    bool isWalkable() const;
    bool isPlantable() const;
};
#endif
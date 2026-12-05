#include "Tile.hpp"
#include "Constants.hpp"

using namespace sf;
using namespace std;

Tile::Tile(const Texture &texture, float size, char t, float x, float y)
    : type(t), walkable(false), plantable(false)
{
    if (t == TILE_ROAD)
        walkable = true;
    else if (t == TILE_GRASS)
    {
        walkable = true;
        plantable = true;
    }

    sprite.setTexture(texture);
    sprite.setPosition(x, y);
    sprite.setScale(size / texture.getSize().x,
                    size / texture.getSize().y);
}

void Tile::draw(RenderWindow &window)
{
    window.draw(sprite);
}

char Tile::getType() const { return type; }
bool Tile::isWalkable() const { return walkable; }
bool Tile::isPlantable() const { return plantable; }

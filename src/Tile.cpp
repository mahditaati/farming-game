#include "Tile.hpp"
#include "Constants.hpp"
#include <iostream>

Tile::Tile(float size, char t, float x, float y)
    : type(t), walkable(false), plantable(false)
{
    string file;

    if (t == 'W')
    {
        file = SPRITE_WALL;
        walkable = false;
        plantable = false;
    }
    else if (t == 'P')
    {
        file = SPRITE_WATER;
        walkable = false;
        plantable = false;
    }
    else if (t == 'R')
    {
        file = SPRITE_PATH;
        walkable = true;
        plantable = false;
    }
    else if (t == 'G')
    {
        file = SPRITE_GROUND;
        walkable = true;
        plantable = true;
    }
    else
    {
        file = SPRITE_GROUND;
        walkable = true;
        plantable = false;
    }

    if (!texture.loadFromFile(file))
        std::cout << "FAILED TO LOAD: " << file << std::endl;

    sprite.setTexture(texture);
    sprite.setPosition(x, y);
    sprite.setScale(size / texture.getSize().x,
                    size / texture.getSize().y);
}

void Tile::draw(RenderWindow &window)
{
    window.draw(sprite);
}

bool Tile::isWalkable() const { return walkable; }
bool Tile::isPlantable() const { return plantable; }

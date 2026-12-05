#include "Map.hpp"
#include "Constants.hpp"
#include <iostream>

using namespace sf;
using namespace std;

Map::Map(float size, float top, const Settings &settings)
    : tileSize(size), offsetY(top)
{
    rows = settings.map.size();
    cols = settings.map[0].size();

    tiles.reserve(rows * cols);
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            char t = settings.map[r][c];
            Vector2f position = tileToPosition(r, c);
            tiles.emplace_back(getTexture(getTileTextureFile(t)), tileSize, t, position.x, position.y);
        }
    }
}

const Texture &Map::getTexture(const string &file)
{
    if (textures.find(file) == textures.end())
    {
        if (!textures[file].loadFromFile(file))
            cerr << "FAILED TO LOAD: " << file << endl;
    }
    return textures[file];
}

const string &Map::getTileTextureFile(char type) const
{
    if (type == TILE_WALL)
        return SPRITE_WALL;
    if (type == TILE_POND)
        return SPRITE_WATER;
    if (type == TILE_ROAD)
        return SPRITE_PATH;
    return SPRITE_GROUND;
}

Vector2f Map::tileToPosition(int row, int col) const
{
    return Vector2f(col * tileSize, offsetY + row * tileSize);
}

void Map::draw(RenderWindow &window, const Font &font)
{
    for (auto &tile : tiles)
        tile.draw(window);

    for (auto &plant : plants)
        plant.draw(window, font);
}

void Map::update(float dt)
{
    for (auto &plant : plants)
        plant.update(dt);
}

bool Map::isInside(int row, int col) const
{
    return row >= 0 && col >= 0 && row < rows && col < cols;
}

bool Map::isWalkable(int row, int col) const
{
    if (!isInside(row, col))
        return false;
    return tiles[row * cols + col].isWalkable();
}

bool Map::isPlantable(int row, int col) const
{
    if (!isInside(row, col))
        return false;
    return tiles[row * cols + col].isPlantable();
}

bool Map::isNextToPond(int row, int col) const
{
    int rowSteps[] = {-1, 1, 0, 0};
    int colSteps[] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++)
    {
        int r = row + rowSteps[i];
        int c = col + colSteps[i];
        if (isInside(r, c) && tiles[r * cols + c].getType() == TILE_POND)
            return true;
    }
    return false;
}

void Map::addPlant(int row, int col, const Settings::PlantData &data)
{
    plants.emplace_back(row, col, tileSize, tileToPosition(row, col), getTexture(data.textureFile), data);
}

int Map::getRows() const
{
    return rows;
}

int Map::getCols() const
{
    return cols;
}

int Map::findPlant(int row, int col) const
{
    for (size_t i = 0; i < plants.size(); i++)
    {
        if (plants[i].getRow() == row && plants[i].getCol() == col)
            return i;
    }
    return -1;
}

bool Map::hasPlant(int row, int col) const
{
    return findPlant(row, col) != -1;
}

int Map::harvestPlantAt(int row, int col)
{
    int index = findPlant(row, col);
    if (index == -1)
        return 0;

    Plant &plant = plants[index];
    if (plant.isDead())
    {
        plants.erase(plants.begin() + index);
        return 0;
    }
    if (!plant.isReady())
        return 0;

    int value = plant.harvest();
    if (!plant.isPerennial())
        plants.erase(plants.begin() + index);
    return value;
}

bool Map::waterPlantAt(int row, int col)
{
    int index = findPlant(row, col);
    if (index == -1)
        return false;
    return plants[index].water();
}

Plant *Map::getPlantAt(int row, int col)
{
    int index = findPlant(row, col);
    if (index == -1)
        return nullptr;
    return &plants[index];
}

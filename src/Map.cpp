#include "Map.hpp"
#include "Constants.hpp"

using namespace sf;
using namespace std;

Map::Map(float size, const Settings &settings)
    : tileSize(size)
{

    rows = settings.map.size();
    cols = settings.map[0].size();

    tiles.reserve(rows * cols);

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            char t = settings.map[r][c];
            float x = c * tileSize;
            float y = r * tileSize;
            tiles.emplace_back(tileSize, t, x, y);
        }
    }
}

void Map::draw(RenderWindow &window)
{
    for (auto &tile : tiles)
        tile.draw(window);

    for (auto &plant : plants)
        plant.draw(window);
}

void Map::update(float dt)
{
    for (auto &plant : plants)
    {
        plant.update(dt);
    }
}

bool Map::isWalkable(int row, int col) const
{
    if (row < 0 || col < 0 || row >= rows || col >= cols)
        return false;

    int index = row * cols + col;
    return tiles[index].isWalkable();
}
void Map::addPlant(int row, int col, const Settings::PlantData &data)
{
    if (data.texturePrefix == "melon")
    {
        plants.emplace_back(
            row, col, tileSize,
            MELON_NORMAL,
            MELON_WITHERED,
            MELON_STAGES,
            data.stageTime,
            data.dryoutTime,
            MELON_PERENNIAL,
            data.profit);
    }
    else if (data.texturePrefix == "pumpkin")
    {
        plants.emplace_back(
            row, col, tileSize,
            PUMPKIN_NORMAL,
            PUMPKIN_WITHERED,
            PUMPKIN_STAGES,
            data.stageTime,
            data.dryoutTime,
            PUMPKIN_PERENNIAL,
            data.profit);
    }
    else if (data.texturePrefix == "pineapple")
    {
        plants.emplace_back(
            row, col, tileSize,
            PINEAPPLE_NORMAL,
            PINEAPPLE_WITHERED,
            PINEAPPLE_STAGES,
            data.stageTime,
            data.dryoutTime,
            PINEAPPLE_PERENNIAL,
            data.profit);
    }
    else if (data.texturePrefix == "wheat")
    {
        plants.emplace_back(
            row, col, tileSize,
            WHEAT_NORMAL,
            WHEAT_WITHERED,
            WHEAT_STAGES,
            data.stageTime,
            data.dryoutTime,
            WHEAT_PERENNIAL,
            data.profit);
    }
}

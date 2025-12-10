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

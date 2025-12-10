#ifndef MAP_HPP
#define MAP_HPP
#include <vector>
#include <SFML/Graphics.hpp>
#include "Tile.hpp"
#include "Settings.hpp"
#include "Plant.hpp"

using namespace sf;
using namespace std;

class Map
{
private:
    vector<Tile> tiles;
    vector<Plant> plants;
    float tileSize;
    int rows;
    int cols;

public:
    Map(float size, const Settings &settings);

    void draw(RenderWindow &window);
    void update(float dt);

    bool isWalkable(int row, int col) const;
    bool hasPlant(int row, int col) const;

    void addPlant(int row, int col, const Settings::PlantData &data);
    void waterPlantAt(int row, int col);

    Plant *getPlantAt(int row, int col);
    int harvestPlantAt(int row, int col);

    int getRows() const;
    int getCols() const;
    bool removeDeadPlantAt(int row, int col);
};
#endif
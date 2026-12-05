#ifndef MAP_HPP
#define MAP_HPP
#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <vector>
#include "Tile.hpp"
#include "settings.hpp"
#include "Plant.hpp"

class Map
{
private:
    std::map<std::string, sf::Texture> textures;
    std::vector<Tile> tiles;
    std::vector<Plant> plants;
    float tileSize;
    float offsetY;
    int rows;
    int cols;

    const sf::Texture &getTexture(const std::string &file);
    const std::string &getTileTextureFile(char type) const;
    bool isInside(int row, int col) const;
    int findPlant(int row, int col) const;

public:
    Map(float size, float top, const Settings &settings);

    void draw(sf::RenderWindow &window, const sf::Font &font);
    void update(float dt);

    bool isWalkable(int row, int col) const;
    bool isPlantable(int row, int col) const;
    bool isNextToPond(int row, int col) const;
    bool hasPlant(int row, int col) const;

    void addPlant(int row, int col, const Settings::PlantData &data);
    bool waterPlantAt(int row, int col);

    Plant *getPlantAt(int row, int col);
    int harvestPlantAt(int row, int col);

    sf::Vector2f tileToPosition(int row, int col) const;
    int getRows() const;
    int getCols() const;
};
#endif

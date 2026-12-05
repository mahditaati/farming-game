#ifndef TOOLBAR_HPP
#define TOOLBAR_HPP
#include <SFML/Graphics.hpp>
#include <vector>
#include "settings.hpp"

class Toolbar
{
private:
    std::vector<sf::Texture> textures;
    std::vector<sf::Sprite> icons;
    sf::Texture emptyCanTexture;
    const sf::Font &font;

    size_t selected;
    bool canIsFull;

    void loadIcon(size_t index, const std::string &file);
    void loadPlantIcon(size_t index, const Settings::PlantData &data);
    void placeIcon(size_t index);

public:
    Toolbar(const Settings &settings, const sf::Font &toolbarFont);

    void select(int key);
    size_t getSelected() const;
    void setWateringCanFull(bool full);
    void draw(sf::RenderWindow &window);
};
#endif

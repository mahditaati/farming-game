#ifndef PLANT_HPP
#define PLANT_HPP
#include <SFML/Graphics.hpp>
#include "settings.hpp"

class Plant
{
private:
    int row;
    int col;
    float tileSize;

    int stage;
    int maxStages;
    int sheetFrames;

    float stageTime;
    float timer;

    float dryoutTime;
    float dryTimer;

    bool needsWater;
    bool dead;
    bool ready;
    bool perennial;
    bool regrowing;

    int profit;

    const sf::Texture *sheet;
    sf::Sprite sprite;

    void updateSprite();
    int getFrame() const;
    void drawTimer(sf::RenderWindow &window, const sf::Font &font);

public:
    Plant(int r, int c, float size, sf::Vector2f position,
          const sf::Texture &sheetTexture, const Settings::PlantData &data);

    void update(float dt);
    bool water();

    bool isDead() const;
    bool isReady() const;
    bool isDrying() const;
    bool isPerennial() const;

    int getRow() const;
    int getCol() const;

    int harvest();

    void draw(sf::RenderWindow &window, const sf::Font &font);
};
#endif

#ifndef PLAYER_HPP
#define PLAYER_HPP
#include <SFML/Graphics.hpp>
#include "Map.hpp"

class Player
{
private:
    sf::Sprite sprite;
    sf::Texture texture;

    int row;
    int col;
    float tileSize;
    float offsetY;

    int coins;
    int waterLeft;
    int maxWater;

    void updatePosition();

public:
    Player(float size, float top, const Settings &settings);

    void handleInput(const Map &map, sf::Keyboard::Key key);
    void draw(sf::RenderWindow &window);

    int getRow() const;
    int getCol() const;

    int getCoins() const;
    void addCoins(int amount);
    bool spendCoins(int amount);

    int getWaterLeft() const;
    void useWater();
    void refillWater();
};
#endif

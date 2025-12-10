#ifndef PLAYER_HPP
#define PLAYER_HPP
#include <SFML/Graphics.hpp>
#include "Map.hpp"

using namespace sf;

class Player
{
private:
    Sprite sprite;
    Texture texture;

    int row;
    int col;
    float tileSize;

    int coins;
    int waterLeft;
    int maxWater;

public:
    Player(float size, int startRow, int startCol);

    void handleInput(const Map &map, Keyboard::Key key);
    void draw(RenderWindow &window);

    int getRow() const;
    int getCol() const;
    void setPosition(int r, int c);

    int getCoins() const;
    void addCoins(int amount);
    bool spendCoins(int amount);

    int getWaterLeft() const;
    void useWater();
    void refillWater();
};
#endif
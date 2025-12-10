#include "Player.hpp"
#include "Constants.hpp"

#include <iostream>

using namespace sf;

Player::Player(float size, int startRow, int startCol)
    : row(startRow), col(startCol), tileSize(size)
{
    if (!texture.loadFromFile(MAIN_CHARACTER))
        std::cout << "FAILED TO LOAD CHARACTER SPRITE\n";

    sprite.setTexture(texture);

    int fullW = texture.getSize().x;
    int fullH = texture.getSize().y;

    int frameW = fullW / 4;
    int frameH = fullH / 4;

    int frameX = 0;
    int frameY = 0;

    sprite.setTextureRect(IntRect(
        frameX * frameW,
        frameY * frameH,
        frameW,
        frameH));

    float scaleX = tileSize / frameW;
    float scaleY = tileSize / frameH;
    sprite.setScale(scaleX, scaleY);

    sprite.setPosition(col * tileSize, row * tileSize);

    coins = 50;
    waterLeft = 5;
    maxWater = 5;
}

void Player::handleInput(const Map &map, Keyboard::Key key)
{
    int newRow = row;
    int newCol = col;

    if (key == Keyboard::W)
        newRow--;
    else if (key == Keyboard::S)
        newRow++;
    else if (key == Keyboard::A)
        newCol--;
    else if (key == Keyboard::D)
        newCol++;

    if (map.isWalkable(newRow, newCol))
    {
        row = newRow;
        col = newCol;
        sprite.setPosition(col * tileSize, row * tileSize);
    }
}

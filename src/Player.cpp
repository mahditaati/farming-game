#include "Player.hpp"
#include "Constants.hpp"
#include <iostream>

using namespace sf;
using namespace std;

Player::Player(float size, float top, const Settings &settings)
    : row(settings.playerStartRow), col(settings.playerStartCol), tileSize(size), offsetY(top),
      coins(settings.INITIAL_COINS), waterLeft(0), maxWater(settings.waterCapacity)
{
    if (!texture.loadFromFile(MAIN_CHARACTER))
        cerr << "FAILED TO LOAD: " << MAIN_CHARACTER << endl;

    sprite.setTexture(texture);

    int frameW = texture.getSize().x / CHARACTER_SHEET_SIZE;
    int frameH = texture.getSize().y / CHARACTER_SHEET_SIZE;
    sprite.setTextureRect(IntRect(0, 0, frameW, frameH));

    float scale = tileSize / frameH;
    sprite.setScale(scale, scale);
    sprite.setOrigin(frameW / 2.f, 0);
    updatePosition();
}

void Player::updatePosition()
{
    sprite.setPosition(col * tileSize + tileSize / 2, offsetY + row * tileSize);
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
        updatePosition();
    }
}

void Player::draw(RenderWindow &window)
{
    window.draw(sprite);
}

int Player::getRow() const { return row; }
int Player::getCol() const { return col; }

int Player::getCoins() const { return coins; }

void Player::addCoins(int amount) { coins += amount; }

bool Player::spendCoins(int amount)
{
    if (coins >= amount)
    {
        coins -= amount;
        return true;
    }
    return false;
}

int Player::getWaterLeft() const { return waterLeft; }

void Player::useWater()
{
    if (waterLeft > 0)
        waterLeft--;
}

void Player::refillWater()
{
    waterLeft = maxWater;
}

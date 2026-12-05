#include "Plant.hpp"
#include "Constants.hpp"
#include <cmath>
#include <string>

using namespace sf;
using namespace std;

Plant::Plant(int r, int c, float size, Vector2f position,
             const Texture &sheetTexture, const Settings::PlantData &data)
    : row(r), col(c), tileSize(size),
      stage(0), maxStages(data.growthStages), sheetFrames(data.sheetFrames),
      stageTime(data.stageTime), timer(0.f),
      dryoutTime(data.dryoutTime), dryTimer(0.f),
      needsWater(false),
      dead(false),
      ready(false),
      perennial(data.perennial),
      regrowing(false),
      profit(data.profit),
      sheet(&sheetTexture)
{
    sprite.setTexture(*sheet);
    sprite.setPosition(position);
    updateSprite();
}

int Plant::getFrame() const
{
    int growthFrames = perennial ? sheetFrames - 1 : sheetFrames;
    if (regrowing)
        return sheetFrames - 1;
    if (maxStages <= 1)
        return growthFrames - 1;
    return stage * (growthFrames - 1) / (maxStages - 1);
}

void Plant::updateSprite()
{
    int frameW = sheet->getSize().x / sheetFrames;
    int frameH = sheet->getSize().y;
    if (frameW == 0 || frameH == 0)
        return;

    sprite.setTextureRect(IntRect(frameW * getFrame(), 0, frameW, frameH));
    float scaleFactor = tileSize / frameH;
    sprite.setScale(scaleFactor, scaleFactor);
    sprite.setOrigin(frameW / 2.f, 0);
    sprite.setPosition(col * tileSize + tileSize / 2, sprite.getPosition().y);

    if (dead)
        sprite.setColor(Color(140, 90, 50));
    else
        sprite.setColor(Color::White);
}

void Plant::update(float dt)
{
    if (dead || ready)
        return;

    if (needsWater)
    {
        dryTimer -= dt;
        if (dryTimer <= 0)
        {
            dead = true;
            needsWater = false;
            updateSprite();
        }
        return;
    }

    timer += dt;
    if (timer >= stageTime)
    {
        needsWater = true;
        dryTimer = dryoutTime;
    }
}

bool Plant::water()
{
    if (!needsWater || dead || ready)
        return false;

    needsWater = false;
    timer = 0.f;
    stage++;
    if (stage >= maxStages - 1)
    {
        ready = true;
        regrowing = false;
    }
    updateSprite();
    return true;
}

bool Plant::isDead() const { return dead; }
bool Plant::isReady() const { return ready; }
bool Plant::isDrying() const { return needsWater; }
bool Plant::isPerennial() const { return perennial; }

int Plant::getRow() const { return row; }
int Plant::getCol() const { return col; }

int Plant::harvest()
{
    if (!ready || dead)
        return 0;

    ready = false;
    if (perennial)
    {
        stage = maxStages - 2;
        regrowing = true;
        timer = 0.f;
        updateSprite();
    }
    return profit;
}

void Plant::drawTimer(RenderWindow &window, const Font &font)
{
    float top = sprite.getPosition().y;
    float left = col * tileSize;

    RectangleShape background(Vector2f(tileSize, TIMER_BAR_HEIGHT));
    background.setPosition(left, top);
    background.setFillColor(Color(40, 40, 40));
    window.draw(background);

    RectangleShape bar(Vector2f(tileSize * dryTimer / dryoutTime, TIMER_BAR_HEIGHT));
    bar.setPosition(left, top);
    bar.setFillColor(Color(60, 160, 255));
    window.draw(bar);

    Text seconds(to_string((int)ceil(dryTimer)), font, SMALL_TEXT_SIZE);
    seconds.setFillColor(Color::White);
    seconds.setOutlineColor(Color::Black);
    seconds.setOutlineThickness(1.f);
    seconds.setPosition(left + 2, top + TIMER_BAR_HEIGHT);
    window.draw(seconds);
}

void Plant::draw(RenderWindow &window, const Font &font)
{
    window.draw(sprite);
    if (needsWater)
        drawTimer(window, font);
}

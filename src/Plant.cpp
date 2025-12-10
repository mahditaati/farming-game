#include "Plant.hpp"
#include <iostream>

using namespace sf;
using namespace std;

Plant::Plant(int r, int c, float size,
             const string &sheetFile,
             const string &witheredFile,
             int stages,
             float stageT,
             float dryT,
             bool per,
             int prof)
    : row(r), col(c), tileSize(size),
      stage(0), maxStages(stages),
      stageTime(stageT), timer(0.f),
      dryoutTime(dryT), dryTimer(0.f),
      needsWater(true),
      dead(false),
      ready(false),
      perennial(per),
      profit(prof)
{
    if (!normalSheet.loadFromFile(sheetFile))
        cout << "FAILED TO LOAD PLANT SHEET: " << sheetFile << endl;

    if (!witheredTexture.loadFromFile(witheredFile))
        cout << "FAILED TO LOAD WITHERED: " << witheredFile << endl;

    sprite.setTexture(normalSheet);
    updateSprite();

    sprite.setPosition(col * tileSize, row * tileSize);

    unsigned int h = normalSheet.getSize().y;
    if (h > 0)
    {
        float scaleFactor = tileSize / static_cast<float>(h);
        sprite.setScale(scaleFactor, scaleFactor);
    }
}

void Plant::updateSprite()
{

    if (dead)
    {
        sprite.setTexture(witheredTexture);

        sprite.setTextureRect(IntRect(
            0, 0,
            witheredTexture.getSize().x,
            witheredTexture.getSize().y));

        float scaleX = tileSize / static_cast<float>(witheredTexture.getSize().x);
        float scaleY = tileSize / static_cast<float>(witheredTexture.getSize().y);
        sprite.setScale(scaleX, scaleY);

        return;
    }

    unsigned int sheetW = normalSheet.getSize().x;
    unsigned int sheetH = normalSheet.getSize().y;

    if (sheetW == 0 || sheetH == 0)
        return;

    int frameW = sheetW / maxStages;
    int frameH = sheetH;

    int frameIndex = ready ? (maxStages - 1) : stage;
    if (frameIndex < 0)
        frameIndex = 0;
    if (frameIndex >= maxStages)
        frameIndex = maxStages - 1;

    sprite.setTexture(normalSheet);
    sprite.setTextureRect(IntRect(frameW * frameIndex, 0, frameW, frameH));

    float scaleFactor = tileSize / static_cast<float>(frameH);
    sprite.setScale(scaleFactor, scaleFactor);
}
void Plant::update(float dt)
{
    if (dead || ready)
        return;

    if (needsWater)
    {
        dryTimer += dt;
        if (dryTimer >= dryoutTime)
        {
            dead = true;
            updateSprite();
        }
        return;
    }

    timer += dt;

    if (timer >= stageTime)
    {
        timer = 0.f;
        stage++;

        if (stage >= maxStages - 1)
        {
            ready = true;
        }
        else
        {
            needsWater = true;
            dryTimer = 0.f;
        }

        updateSprite();
    }
}

void Plant::water()
{
    if (dead || ready)
        return;

    needsWater = false;
    dryTimer = 0.f;
    timer = 0.f;
}

void Plant::kill()
{
    dead = true;
    ready = false;
    updateSprite();
}

bool Plant::isDead() const { return dead; }
bool Plant::isReady() const { return ready; }
bool Plant::isDrying() const { return needsWater; }

int Plant::getRow() const { return row; }
int Plant::getCol() const { return col; }

int Plant::getProfit() const { return profit; }

int Plant::harvest()
{
    if (!ready || dead)
        return 0;

    int value = profit;

    if (perennial)
    {
        ready = false;
        dead = false;
        stage = 0;
        needsWater = true;
        timer = 0.f;
        dryTimer = 0.f;
        updateSprite();
    }
    else
    {
        dead = true;
        ready = false;
        updateSprite();
    }

    return value;
}

void Plant::draw(RenderWindow &window)
{
    window.draw(sprite);
}

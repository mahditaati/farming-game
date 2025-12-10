#ifndef PLANT_HPP
#define PLANT_HPP
#include <SFML/Graphics.hpp>
#include <string>

using namespace sf;
using namespace std;

class Plant
{
private:
    int row;
    int col;
    float tileSize;

    int stage;
    int maxStages;

    float stageTime;
    float timer;

    float dryoutTime;
    float dryTimer;

    bool needsWater;
    bool dead;
    bool ready;
    bool perennial;

    int profit;

    Texture normalSheet;
    Texture witheredTexture;
    Sprite sprite;

    void updateSprite();

public:
    Plant(int r, int c, float size,
          const string &sheetFile,
          const string &witheredFile,
          int stages,
          float stageTime,
          float dryoutTime,
          bool perennial,
          int profit);

    void update(float dt);
    void water();
    void kill();

    bool isDead() const;
    bool isReady() const;
    bool isDrying() const;

    int getRow() const;
    int getCol() const;

    int getProfit() const;

    int harvest();

    void draw(RenderWindow &window);
};
#endif
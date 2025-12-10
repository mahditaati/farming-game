#ifndef GAME_HPP
#define GAME_HPP
#include <SFML/Graphics.hpp>
#include <string>

#include "Map.hpp"
#include "Player.hpp"
#include "Settings.hpp"
#include "Toolbar.hpp"

using namespace sf;
using namespace std;

class Game
{
private:
    Settings settings;
    float tileSize;
    RenderWindow window;
    Map map;
    Player player;
    Toolbar toolbar;

    Font font;
    Text hudCoins;
    Text hudWater;
    Text hudPlantStatus;

    void tryPlant();
    void tryWater();
    void tryHarvest();
    float timeLeft;
    Text hudTimer;
    bool gameOver;
    bool gameWon;
    void tryRefillWater();

public:
    Game();
    void run();
};
#endif
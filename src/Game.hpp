#ifndef GAME_HPP
#define GAME_HPP
#include <SFML/Graphics.hpp>
#include <string>

#include "Map.hpp"
#include "Player.hpp"
#include "settings.hpp"
#include "Toolbar.hpp"

class Game
{
private:
    Settings settings;
    float tileSize;
    sf::RenderWindow window;
    sf::Font font;
    Map map;
    Player player;
    Toolbar toolbar;

    sf::Text hudCoins;
    sf::Text hudWater;
    sf::Text hudTimer;
    sf::Text hudPlantStatus;
    std::string message;

    sf::Clock gameClock;
    float timeLeft;
    bool gameOver;
    bool gameWon;

    void setupText(sf::Text &text, int size, sf::Color color, float x, float y);
    void handleEvents();
    void useTool(int key);
    void update(float dt);
    void updateHud();
    void draw();
    void drawEndScreen();

    void tryPlant(const Settings::PlantData &plantData);
    void tryWater();
    void tryHarvest();
    void tryRefillWater();

public:
    Game();
    void run();
};
#endif

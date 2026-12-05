#include "Game.hpp"
#include "Constants.hpp"
#include <cmath>
#include <iostream>

using namespace sf;
using namespace std;

Game::Game()
    : settings(),
      tileSize(TILE_SIZE),
      window(VideoMode(settings.windowWidth, settings.windowHeight), "Farming Game", Style::Titlebar | Style::Close),
      map(tileSize, TOOLBAR_HEIGHT, settings),
      player(tileSize, TOOLBAR_HEIGHT, settings),
      toolbar(settings, font)
{
    if (!font.loadFromFile(FONT))
        cerr << "FAILED TO LOAD: " << FONT << endl;
    window.setFramerateLimit(60);

    setupText(hudCoins, HUD_TEXT_SIZE, Color::Yellow, HUD_X, 10);
    setupText(hudWater, HUD_TEXT_SIZE, Color::Cyan, HUD_X, 40);
    setupText(hudTimer, HUD_TEXT_SIZE, Color::White, HUD_X, 70);
    setupText(hudPlantStatus, HUD_TEXT_SIZE, Color::White, HUD_X, 130);

    timeLeft = settings.TOTAL_TIME;
    gameOver = false;
    gameWon = false;
}

void Game::setupText(Text &text, int size, Color color, float x, float y)
{
    text.setFont(font);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setPosition(x, y);
}

void Game::run()
{
    Clock clock;
    gameClock.restart();
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        handleEvents();
        if (!gameOver)
            update(dt);
        draw();
    }
}

void Game::handleEvents()
{
    Event event;
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
            window.close();

        if (gameOver || event.type != Event::KeyPressed)
            continue;

        Keyboard::Key key = event.key.code;
        if (key == Keyboard::W || key == Keyboard::A ||
            key == Keyboard::S || key == Keyboard::D)
        {
            player.handleInput(map, key);
            message = "";
        }
        else if (key >= Keyboard::Num0 && key <= Keyboard::Num5)
            useTool(key - Keyboard::Num0);
        else if (key >= Keyboard::Numpad0 && key <= Keyboard::Numpad5)
            useTool(key - Keyboard::Numpad0);
    }
}

void Game::useTool(int key)
{
    toolbar.select(key);
    if (key == KEY_SICKLE)
        tryHarvest();
    else if (key == KEY_WATERING_CAN)
    {
        if (map.isNextToPond(player.getRow(), player.getCol()))
            tryRefillWater();
        else
            tryWater();
    }
    else if (key == KEY_PUMPKIN)
        tryPlant(settings.pumpkin);
    else if (key == KEY_MELON)
        tryPlant(settings.melon);
    else if (key == KEY_PINEAPPLE)
        tryPlant(settings.pineapple);
    else if (key == KEY_WHEAT)
        tryPlant(settings.wheat);
}

void Game::update(float dt)
{
    timeLeft = settings.TOTAL_TIME - gameClock.getElapsedTime().asSeconds();
    map.update(dt);
    toolbar.setWateringCanFull(player.getWaterLeft() > 0);

    if (player.getCoins() >= settings.TARGET_COINS)
    {
        gameOver = true;
        gameWon = true;
    }
    else if (timeLeft <= 0)
    {
        timeLeft = 0;
        gameOver = true;
        gameWon = false;
    }
}

void Game::updateHud()
{
    hudCoins.setString("Coins: " + to_string(player.getCoins()) + "/" + to_string(settings.TARGET_COINS));
    hudWater.setString("Water: " + to_string(player.getWaterLeft()) + "/" + to_string(settings.waterCapacity));
    hudTimer.setString("Time: " + to_string((int)ceil(timeLeft)));

    if (!message.empty())
    {
        hudPlantStatus.setString(message);
        return;
    }
    Plant *plant = map.getPlantAt(player.getRow(), player.getCol());
    if (plant == nullptr)
        hudPlantStatus.setString("");
    else if (plant->isDead())
        hudPlantStatus.setString("Plant: dead");
    else if (plant->isReady())
        hudPlantStatus.setString("Plant: ready");
    else if (plant->isDrying())
        hudPlantStatus.setString("Plant: needs water");
    else
        hudPlantStatus.setString("Plant: growing");
}

void Game::drawEndScreen()
{
    RectangleShape shade(Vector2f(window.getSize().x, window.getSize().y));
    shade.setFillColor(Color(0, 0, 0, 170));
    window.draw(shade);

    Text text(gameWon ? "You Win!" : "You Lose!", font, END_TEXT_SIZE);
    text.setFillColor(gameWon ? Color::Green : Color::Red);
    FloatRect b = text.getLocalBounds();
    text.setOrigin(b.left + b.width / 2, b.top + b.height / 2);
    text.setPosition(window.getSize().x / 2, window.getSize().y / 2);
    window.draw(text);
}

void Game::draw()
{
    updateHud();
    window.clear(Color::Black);
    map.draw(window, font);
    player.draw(window);
    toolbar.draw(window);
    window.draw(hudCoins);
    window.draw(hudWater);
    window.draw(hudTimer);
    window.draw(hudPlantStatus);
    if (gameOver)
        drawEndScreen();
    window.display();
}

void Game::tryPlant(const Settings::PlantData &plantData)
{
    int r = player.getRow();
    int c = player.getCol();

    if (!map.isPlantable(r, c) || map.hasPlant(r, c))
        return;

    if (!player.spendCoins(plantData.price))
    {
        message = "Not enough coins";
        return;
    }

    map.addPlant(r, c, plantData);
    message = "";
}

void Game::tryWater()
{
    if (player.getWaterLeft() <= 0)
    {
        message = "Can is empty";
        return;
    }

    if (map.waterPlantAt(player.getRow(), player.getCol()))
    {
        player.useWater();
        message = "";
    }
}

void Game::tryHarvest()
{
    int r = player.getRow();
    int c = player.getCol();

    Plant *plant = map.getPlantAt(r, c);
    if (!plant || (!plant->isDead() && !plant->isReady()))
        return;

    bool wasDead = plant->isDead();
    int value = map.harvestPlantAt(r, c);
    player.addCoins(value);
    if (wasDead)
        message = "Removed dead plant";
    else
        message = "Harvested +" + to_string(value);
}

void Game::tryRefillWater()
{
    player.refillWater();
    message = "Water refilled";
}

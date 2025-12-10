#include "Game.hpp"
#include "Constants.hpp"

using namespace sf;
using namespace std;

Game::Game()
    : settings(),
      tileSize(48),
      window(VideoMode(settings.windowWidth, settings.windowHeight), "SDV"),
      map(tileSize, settings),
      player(tileSize, 1, 1),
      toolbar()
{
    font.loadFromFile(FONT);

    hudCoins.setFont(font);
    hudCoins.setCharacterSize(24);
    hudCoins.setFillColor(Color::White);
    hudCoins.setPosition(800, 10);

    hudWater.setFont(font);
    hudWater.setCharacterSize(24);
    hudWater.setFillColor(Color::Cyan);
    hudWater.setPosition(800, 40);

    hudPlantStatus.setFont(font);
    hudPlantStatus.setCharacterSize(20);
    hudPlantStatus.setFillColor(Color::White);
    hudPlantStatus.setPosition(10, 680);

    timeLeft = settings.totalTime;
    gameOver = false;
    gameWon = false;

    hudTimer.setFont(font);
    hudTimer.setCharacterSize(24);
    hudTimer.setFillColor(Color::White);
    hudTimer.setPosition(800, 70);
}

void Game::run()
{
    Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        if (!gameOver)
        {
            timeLeft -= dt;
            if (timeLeft <= 0)
            {
                timeLeft = 0;
                gameOver = true;
                gameWon = (player.getCoins() >= settings.coinsTarget);
            }
        }

        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (gameOver)
                continue;

            if (event.type == Event::KeyPressed)
            {
                Keyboard::Key key = event.key.code;

                if (key == Keyboard::W || key == Keyboard::A ||
                    key == Keyboard::S || key == Keyboard::D)
                {
                    player.handleInput(map, key);
                }

                if (key == Keyboard::E)
                    tryPlant();

                if (key == Keyboard::Q)
                    tryWater();

                if (key == Keyboard::F)
                    tryHarvest();

                if (key == Keyboard::R)
                    tryRefillWater();

                if (key >= Keyboard::Num0 && key <= Keyboard::Num5)
                    toolbar.handleKey(key - Keyboard::Num0);
            }
        }

        map.update(dt);

        hudCoins.setString("Coins: " + to_string(player.getCoins()));
        hudWater.setString("Water: " + to_string(player.getWaterLeft()));
        hudTimer.setString("Time: " + to_string((int)timeLeft));

        Plant *plant = map.getPlantAt(player.getRow(), player.getCol());
        if (plant == nullptr)
        {
            hudPlantStatus.setString("");
        }
        else
        {
            if (plant->isDead())
                hudPlantStatus.setString("Plant: DEAD");
            else if (plant->isReady())
                hudPlantStatus.setString("Plant: READY TO HARVEST");
            else if (plant->isDrying())
                hudPlantStatus.setString("Plant: NEEDS WATER");
            else
                hudPlantStatus.setString("Plant: Growing...");
        }

        window.clear(Color::Black);
        map.draw(window);
        player.draw(window);
        toolbar.draw(window);
        window.draw(hudCoins);
        window.draw(hudWater);
        window.draw(hudPlantStatus);
        window.draw(hudTimer);

        if (gameOver)
        {
            Text text;
            text.setFont(font);
            text.setCharacterSize(48);
            text.setFillColor(Color::White);

            if (gameWon)
                text.setString("YOU WIN!");
            else
                text.setString("YOU LOSE!");

            FloatRect b = text.getLocalBounds();
            text.setOrigin(b.width / 2, b.height / 2);
            text.setPosition(window.getSize().x / 2, window.getSize().y / 2);

            window.draw(text);
        }

        window.display();
    }
}

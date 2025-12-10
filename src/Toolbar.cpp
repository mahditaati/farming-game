#include "Toolbar.hpp"
#include "Constants.hpp"
#include <iostream>

using namespace sf;

Toolbar::Toolbar()
{
    selected = 0;
    iconSize = 40;
    padding = 12;

    vector<string> files = {
        ICON_SCYTHE,
        ICON_WATERING,
        MELON_NORMAL,
        PUMPKIN_NORMAL,
        PINEAPPLE_NORMAL,
        WHEAT_NORMAL};

    vector<int> stages = {
        1,
        1,
        MELON_STAGES,
        PUMPKIN_STAGES,
        PINEAPPLE_STAGES,
        WHEAT_STAGES};

    textures.resize(files.size());
    icons.resize(files.size());

    for (size_t i = 0; i < files.size(); i++)
    {
        if (!textures[i].loadFromFile(files[i]))
            cout << "FAILED TO LOAD TOOLBAR ICON: " << files[i] << endl;

        icons[i].setTexture(textures[i]);

        int texW = textures[i].getSize().x;
        int texH = textures[i].getSize().y;

        if (i >= 2)
        {
            int frameW = texW / stages[i];
            icons[i].setTextureRect(IntRect(
                frameW * (stages[i] - 1),
                0,
                frameW,
                texH));
        }

        float scale = iconSize / icons[i].getLocalBounds().height;
        icons[i].setScale(scale, scale);

        icons[i].setPosition(20 + i * (iconSize + padding), 10);
    }
}

void Toolbar::handleKey(int key)
{
    if (key >= 0 && key <= 5)
        selected = static_cast<size_t>(key);
}

size_t Toolbar::getSelected() const
{
    return selected;
}

void Toolbar::draw(RenderWindow &window)
{
    RectangleShape bar(Vector2f(340, 60));
    bar.setFillColor(Color(50, 50, 50));
    bar.setPosition(10, 5);
    window.draw(bar);

    for (size_t i = 0; i < icons.size(); i++)
    {
        if (i == selected)
            icons[i].setColor(Color(255, 255, 120));
        else
            icons[i].setColor(Color::White);

        window.draw(icons[i]);
    }
}

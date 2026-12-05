#include "Toolbar.hpp"
#include "Constants.hpp"
#include <iostream>
#include <string>

using namespace sf;
using namespace std;

const size_t TOOL_COUNT = 6;

Toolbar::Toolbar(const Settings &settings, const Font &toolbarFont)
    : font(toolbarFont), selected(KEY_SICKLE), canIsFull(true)
{
    textures.resize(TOOL_COUNT);
    icons.resize(TOOL_COUNT);

    loadIcon(KEY_SICKLE, ICON_SCYTHE);
    loadIcon(KEY_WATERING_CAN, ICON_WATERING_FULL);
    loadPlantIcon(KEY_PUMPKIN, settings.pumpkin);
    loadPlantIcon(KEY_MELON, settings.melon);
    loadPlantIcon(KEY_PINEAPPLE, settings.pineapple);
    loadPlantIcon(KEY_WHEAT, settings.wheat);

    if (!emptyCanTexture.loadFromFile(ICON_WATERING_EMPTY))
        cerr << "FAILED TO LOAD: " << ICON_WATERING_EMPTY << endl;
    setWateringCanFull(false);
}

void Toolbar::loadIcon(size_t index, const string &file)
{
    if (!textures[index].loadFromFile(file))
        cerr << "FAILED TO LOAD: " << file << endl;
    icons[index].setTexture(textures[index], true);
    placeIcon(index);
}

void Toolbar::loadPlantIcon(size_t index, const Settings::PlantData &data)
{
    loadIcon(index, data.textureFile);
    int frameW = textures[index].getSize().x / data.sheetFrames;
    int ripeFrame = data.perennial ? data.sheetFrames - 2 : data.sheetFrames - 1;
    icons[index].setTextureRect(IntRect(frameW * ripeFrame, 0, frameW, textures[index].getSize().y));
    placeIcon(index);
}

void Toolbar::placeIcon(size_t index)
{
    FloatRect bounds = icons[index].getLocalBounds();
    float scale = ICON_SIZE / max(bounds.width, bounds.height);
    icons[index].setScale(scale, scale);
    icons[index].setPosition(20 + index * (ICON_SIZE + ICON_PADDING), 10);
}

void Toolbar::select(int key)
{
    if (key >= 0 && key < (int)TOOL_COUNT)
        selected = key;
}

size_t Toolbar::getSelected() const
{
    return selected;
}

void Toolbar::setWateringCanFull(bool full)
{
    if (full == canIsFull)
        return;
    canIsFull = full;
    if (full)
        icons[KEY_WATERING_CAN].setTexture(textures[KEY_WATERING_CAN], true);
    else
        icons[KEY_WATERING_CAN].setTexture(emptyCanTexture, true);
    placeIcon(KEY_WATERING_CAN);
}

void Toolbar::draw(RenderWindow &window)
{
    RectangleShape bar(Vector2f(TOOL_COUNT * (ICON_SIZE + ICON_PADDING) + ICON_PADDING, TOOLBAR_HEIGHT - 10));
    bar.setFillColor(Color(50, 50, 50));
    bar.setPosition(10, 5);
    window.draw(bar);

    for (size_t i = 0; i < icons.size(); i++)
    {
        float x = 20 + i * (ICON_SIZE + ICON_PADDING);
        if (i == selected)
        {
            RectangleShape frame(Vector2f(ICON_SIZE + 6, ICON_SIZE + 6));
            frame.setPosition(x - 3, 7);
            frame.setFillColor(Color::Transparent);
            frame.setOutlineColor(Color(255, 255, 120));
            frame.setOutlineThickness(2.f);
            window.draw(frame);
        }
        window.draw(icons[i]);

        Text number(to_string(i), font, SMALL_TEXT_SIZE);
        number.setFillColor(Color::White);
        number.setPosition(x + ICON_SIZE - 8, ICON_SIZE + 8);
        window.draw(number);
    }
}

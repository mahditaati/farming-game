#ifndef TOOLBAR_HPP
#define TOOLBAR_HPP
#include <SFML/Graphics.hpp>
#include <vector>

using namespace sf;
using namespace std;

class Toolbar
{
private:
    vector<Texture> textures;
    vector<Sprite> icons;

    size_t selected;
    float iconSize;
    float padding;

public:
    Toolbar();

    void handleKey(int key);
    size_t getSelected() const;
    void draw(RenderWindow &window);
};
#endif
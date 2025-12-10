#ifndef SETTINGS_HPP
#define SETTINGS_HPP

#include <string>
#include <vector>
using namespace std;

class Settings
{
public:
    const unsigned int windowWidth = 1080;
    const unsigned int windowHeight = 720;

    const int initialCoins = 50;
    const int coinsTarget = 200;
    const float totalTime = 120.0f;

    const int waterCapacity = 5;
    const float dryoutDefault = 5.0f;

    const vector<string> map = {
        "WWWWWWWWWWWWWWWW",
        "WGGGWPRRRRRGGGGW",
        "WGGGWRRRRRRRRGGW",
        "WGGRRRWWWRRRRGGW",
        "WGGRRRPPPRRRRGGW",
        "WWWRRRPPPRRRRGGW",
        "WPPRRRPPPRRRRGGW",
        "WWWRRRWWWRRRRGGW",
        "WGGRRRRRRRRRRGGW",
        "WGGGWWWRWWWRWWWW",
        "WGGGGGWRRWRRGGGW",
        "WGGGGGWRRWRRGGGW",
        "WWWWWWWWWWWWWWWW"};

    class PlantData
    {
    public:
        int price;
        int profit;
        int stages;
        float stageTime;
        float dryoutTime;
        bool perennial;
        string texturePrefix;

        PlantData(int price, int profit, int stages,
                  float stageTime, float dryoutTime,
                  bool perennial, const string &prefix)
            : price(price), profit(profit), stages(stages),
              stageTime(stageTime), dryoutTime(dryoutTime),
              perennial(perennial), texturePrefix(prefix) {}
    };

    const PlantData wheat =
        PlantData(
            0,
            5,
            6,
            2.0f,
            5.0f,
            false,
            "wheat");

    const PlantData melon =
        PlantData(
            10,
            20,
            6,
            3.0f,
            5.0f,
            false,
            "melon");

    const PlantData pumpkin =
        PlantData(
            15,
            30,
            7,
            3.5f,
            5.0f,
            false,
            "pumpkin");

    const PlantData pineapple =
        PlantData(
            30,
            40,
            8,
            4.0f,
            5.0f,
            true,
            "pineapple");
};
#endif

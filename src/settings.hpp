#ifndef SETTINGS_HPP
#define SETTINGS_HPP

#include <string>
#include <vector>

class Settings
{
public:
    const unsigned int windowWidth = 1080;
    const unsigned int windowHeight = 720;

    const int INITIAL_COINS = 50;
    const int TARGET_COINS = 300;
    const float TOTAL_TIME = 180.0f;

    const int waterCapacity = 5;
    const int playerStartRow = 1;
    const int playerStartCol = 1;

    const std::vector<std::string> map = {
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
        int growthStages;
        float stageTime;
        float dryoutTime;
        bool perennial;
        std::string textureFile;
        int sheetFrames;

        PlantData(int price, int profit, int growthStages,
                  float stageTime, float dryoutTime,
                  bool perennial, const std::string &textureFile, int sheetFrames)
            : price(price), profit(profit), growthStages(growthStages),
              stageTime(stageTime), dryoutTime(dryoutTime),
              perennial(perennial), textureFile(textureFile), sheetFrames(sheetFrames) {}
    };

    const PlantData wheat =
        PlantData(
            0,
            8,
            3,
            3.0f,
            8.0f,
            false,
            "assets/sprites/wheat.png",
            6);

    const PlantData melon =
        PlantData(
            15,
            40,
            4,
            4.0f,
            8.0f,
            false,
            "assets/sprites/melon.png",
            6);

    const PlantData pumpkin =
        PlantData(
            20,
            55,
            4,
            5.0f,
            10.0f,
            false,
            "assets/sprites/pumpkin.png",
            7);

    const PlantData pineapple =
        PlantData(
            40,
            45,
            5,
            5.0f,
            10.0f,
            true,
            "assets/sprites/pineapple.png",
            8);
};
#endif

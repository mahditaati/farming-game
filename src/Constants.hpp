#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP
#include <string>

const std::string SPRITE_WALL = "assets/sprites/wall_corner.png";
const std::string SPRITE_WATER = "assets/sprites/water.png";
const std::string SPRITE_GROUND = "assets/sprites/grass.png";
const std::string SPRITE_PATH = "assets/sprites/Road.png";
const std::string ICON_SCYTHE = "assets/sprites/sickle.png";
const std::string ICON_WATERING_FULL = "assets/sprites/watering_can_full.png";
const std::string ICON_WATERING_EMPTY = "assets/sprites/watering_can_empty.png";
const std::string MAIN_CHARACTER = "assets/sprites/main_character.png";
const std::string FONT = "assets/fonts/BigBlueTerm437NerdFont-Regular.ttf";

const char TILE_GRASS = 'G';
const char TILE_WALL = 'W';
const char TILE_POND = 'P';
const char TILE_ROAD = 'R';

const int KEY_SICKLE = 0;
const int KEY_WATERING_CAN = 1;
const int KEY_PUMPKIN = 2;
const int KEY_MELON = 3;
const int KEY_PINEAPPLE = 4;
const int KEY_WHEAT = 5;

const float TILE_SIZE = 48.0f;
const float TOOLBAR_HEIGHT = 70.0f;
const float ICON_SIZE = 40.0f;
const float ICON_PADDING = 12.0f;
const int CHARACTER_SHEET_SIZE = 4;

const float HUD_X = 800.0f;
const int HUD_TEXT_SIZE = 22;
const int SMALL_TEXT_SIZE = 12;
const int END_TEXT_SIZE = 56;
const float TIMER_BAR_HEIGHT = 5.0f;
#endif

# Farming Game

[![build](https://github.com/mahditaati/farming-game/actions/workflows/build.yml/badge.svg)](https://github.com/mahditaati/farming-game/actions/workflows/build.yml)

A small farming game in C++20 with SFML. The farmer walks on a grid, plants seeds,
waters them in time and harvests them to reach a coin target before the day ends.
It started as a team project for the Advanced Programming course at the University of Tehran (Fall 2025).

![screenshot](docs/screenshot.png)

## What is implemented

- The map comes from `src/settings.hpp`: `G` grass (plantable), `R` road, `W` wall, `P` pond.
  The farmer moves one cell at a time with `W` `A` `S` `D`.
- Toolbar keys (the key both selects the item and uses it on the current cell)
  - `0` sickle: harvest a ready plant, or clear a dead one (no coins)
  - `1` watering can: fill it next to a pond, or water the plant under the farmer
  - `2` pumpkin, `3` blue melon, `4` pineapple, `5` wheat: plant on an empty grass cell if there are enough coins
- Each plant stays `stageTime` seconds in a stage, then shows a countdown.
  Watering before the countdown ends moves it to the next stage; otherwise it dries out.
- After the last stage the plant is ready and needs no more water.
  Pineapple stays after harvest and only repeats its last stage; the others leave the cell empty.
- The watering can starts empty and looks different when it is empty or full.
- Coins, water, time and the state of the plant under the farmer are shown on the right.
- The player wins as soon as the coins reach `TARGET_COINS`, and loses when `TOTAL_TIME` runs out.

Prices, profits, stages, times and the map are all in `src/settings.hpp`.

## Build and run

Requires a C++20 compiler, `make` and SFML 2.6.

Ubuntu:

```bash
sudo apt install libsfml-dev
make
./farming-game
```

macOS (Homebrew):

```bash
brew install sfml@2
make SFML_DIR=$(brew --prefix sfml@2)
./farming-game
```

Run it from the repo folder, because it reads `assets/` from the current folder.

## Files

- `src/Game.*`: game loop, keys, timer, HUD, win and lose screen
- `src/Map.*`: tiles, plants on the map and the shared textures
- `src/Tile.*`: one map cell
- `src/Plant.*`: growth stages, watering countdown, drying out and harvest
- `src/Player.*`: grid movement, coins and water
- `src/Toolbar.*`: toolbar icons and the selected item
- `src/settings.hpp`: game settings (the course gave the first version of this file)
- `src/Constants.hpp`: asset paths, keys and layout numbers

## Assets

- Sprites in `assets/sprites` come from the course's starter files.
- Font: BigBlueTerm437 Nerd Font, (c) 2015 VileR, licensed under CC BY-SA 4.0.

## Team

- [mahditaati](https://github.com/mahditaati)
- [zhrazaki](https://github.com/zhrazaki)

# Bomberman-Game-Cpp

A classic Bomberman-style arcade game built in C++ with SFML, featuring grid-based movement, bombs, enemies, portals, and collectible powerups.

## About (GitHub repo short description)

Use this for your GitHub **About** field:

`Classic Bomberman-style game in C++/SFML with bombs, enemies, portals, and powerups.`

## Project Overview

This project recreates core Bomberman gameplay in a 2D tile-based world:

- Move across a block-based map.
- Place bombs to destroy breakable walls and defeat enemies.
- Avoid enemy contact and explosion damage.
- Find and enter portals to progress.
- Collect powerups to improve gameplay.

## Features

- C++ object-oriented game structure (`Player`, `Enemy`, `Bomb`, `Wall`, `Portal`)
- SFML-based rendering and input handling
- Tile/grid collision logic
- Basic save file support (`savedGame.txt`)
- Sprite-based visuals for player, creeps, bombs, flames, blocks, and UI/menu assets

## Controls

Controls are handled in the game loop and may vary slightly by implementation, but typically include:

- `Arrow keys` or `WASD` for movement
- `Space` to place bomb

## Build And Run

### Windows (Visual Studio)

1. Open `SFML GAME.sln` in Visual Studio.
2. Ensure SFML include/lib paths are configured (or use the included `External/SFML` layout).
3. Build the project (Debug/Release, x64).
4. Run from Visual Studio.

### Notes

- This repository includes game assets under `Sprites/`.
- Keep folder structure intact so textures/resources load correctly.

## Repository Structure

- `main.cpp`: Main game loop, state handling, and core orchestration
- `player.*`: Player behavior, movement, rendering
- `enemy.*`: Enemy behavior and updates
- `bomb.*`: Bomb timing and explosion logic
- `wall.*`: Wall/block interactions
- `portal.*`: Level progression portal logic
- `Sprites/`: Game art assets
- `External/SFML/`: SFML headers/libs used by the Visual Studio project

## Detailed Info (for README scroll section)

If you want a short paragraph for the detailed section people see after opening the repo:

"Bomberman-Game-Cpp is a coursework-style C++ game project that implements classic Bomberman mechanics using SFML. The codebase uses a modular entity design, where player, enemies, bombs, walls, and portals are separated into focused classes. The project includes sprite assets and Visual Studio solution files so the game can be built and run with minimal setup on Windows."

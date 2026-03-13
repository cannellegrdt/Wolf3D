# Wolf3D

> 3D first-person shooter using raycasting - EPITECH G-ING-210 Project

---

## Table of contents
1. [Overview](#overview)
2. [Dependencies](#dependencies)
3. [Compilation](#compilation)
4. [Usage](#usage)
5. [Controls](#controls)
6. [Features](#features)
    a) [Gameplay & Mechanics](#gameplay--mechanics)
    b) [Weapons](#weapons)
    c) [Enemies](#enemies)
    d) [Environment](#environment)
    e) [User Interface](#user-interface)
7. [Map format](#map-format)
8. [Save system](#save-system)
9. [Project architecture](#project-architecture)

---

## Overview

**Wolf3D** is a clone of the classic game *Wolfenstein 3D*, developed in C using the CSFML library. It implements a 3D first-person view inside a maze using the **raycasting** rendering technique.

The project features a complete gameplay loop: a main menu, procedurally generated levels, multiple enemy types with AI, several weapons, a flashlight, particle effects, a HUD, a mini-map, and a save system.

Subject is in [G-ING-210_wolf3d.pdf](G-ING-210_wolf3d.pdf).

---

## Dependencies

The project requires the **CSFML** library. Use `make install` to install it automatically:

```sh
make install
```

| OS | Package manager | Package installed |
| --- | --- | --- |
| Linux (Debian/Ubuntu) | `apt-get` | `libcsfml-dev` |
| macOS | `brew` | `csfml` |
| Windows | MSYS2 `pacman` | `mingw-w64-x86_64-csfml` |

> On Windows, [MSYS2](https://www.msys2.org) must be installed first. `make install` will display the command to run in the MSYS2 terminal.

---

## Compilation

```sh
# Compile the project
make

# Clean object files
make clean

# Remove everything (objects + binary)
make fclean

# Recompile from scratch
make re
```

---

## Usage

```sh
./wolf3d [OPTIONS]
```

The game opens in windowed mode by default. Resolution and window mode can be changed from the settings menu or via command-line options.

If an error occurs, the program exits with code `84`. On success, it exits with code `0`.

### Options

| Option | Description | Default |
| --- | --- | --- |
| `-h`, `--help` | Display the help message | — |
| `-w`, `--width` | Set window width (range: 800–3840) | `1600` |
| `-hg`, `--height` | Set window height (range: 600–2160) | `900` |
| `-t`, `--title` | Set window title | `"Wolf3d"` |
| `-f`, `--framerate` | Set target framerate | `60` |
| `-l`, `--load` | Load game from a `.json` save file | — |
| `-vm`, `--vol_music` | Set music volume (range: 0–100) | `50` |
| `-vs`, `--vol_sfx` | Set SFX volume (range: 0–100) | `50` |

---

## Controls

### Movement

| Key | Action |
| --- | --- |
| `Z` / `W` / `↑` | Move forward |
| `S` / `↓` | Move backward |
| `Q` / `A` | Strafe left |
| `D` | Strafe right |
| `←` / `→` | Rotate camera |
| `Shift` | Sprint |
| `Mouse` | Look around / Move forward & backward |

### Combat

| Key | Action |
| --- | --- |
| `Left click` / `Ctrl` | Shoot / Attack |
| `1` – `5` | Switch weapon (Fist / Pistol / Shotgun / Super Shotgun / Chaingun) |
| `Scroll wheel` | Cycle weapons |

### Interface

| Key | Action |
| --- | --- |
| `Tab` | Toggle mini-map |
| `Scroll wheel` | Zoom mini-map (when active) |
| `L` | Toggle flashlight |
| `F` | Toggle fullscreen |
| `R` | Reset map |
| `Escape` | Pause / Back to menu |

### Menu navigation

| Key | Action |
| --- | --- |
| `↑` / `↓` | Navigate options |
| `Enter` / `Space` | Select |
| `Mouse` | Click to select |
| `Escape` | Back / Cancel |

### Gamepad (Xbox / PlayStation)

Plug-and-play support — no configuration needed.

| Input | Action |
| --- | --- |
| Left stick | Move / Strafe |
| Right trigger | Shoot |
| Left trigger | Sprint |
| `LB` / `L1` | Previous weapon |
| `RB` / `R1` | Next weapon |
| Button 6 | Toggle mini-map |
| Button 7 | Pause / Menu |

---

## Features

### Gameplay & Mechanics

- **First-person perspective** rendered via raycasting
- **Basic movements**: forward, backward, left, right, mouse look
- **Collision system**: prevents walking through walls
- **Flashlight**: toggleable light source illuminating the environment
- **Particle effects**: bullet impacts, explosions, muzzle flash
- **Frame-rate independent** animations and movements (clock-based)
- **Animated sprites** via sprite sheets (enemies, weapons, particles)

### Weapons

Five weapons are available, each with its own sprite, animations, sound effects, and ammunition count:

| Weapon | Key |
| --- | --- |
| Fist | `1` |
| Pistol | `2` |
| Shotgun | `3` |
| Super Shotgun | `4` |
| Chaingun | `5` |

### Enemies

Three enemy types with distinct behaviors, line-of-sight detection, pathfinding, and animations (walk, shoot, hurt, death):

| Enemy | Behavior |
| --- | --- |
| Soldier | Standard patrol and shoot |
| Shotgun Guy | Shotgun burst at close range |
| Imp | Fast, aggressive melee/ranged |

### Environment

- **Raycasting renderer**: textured walls, floor, and ceiling
- **Procedurally generated levels**: each run generates a unique labyrinthine map
- **Wall textures** with orientation-based shading
- **Floor & ceiling** rendering

### User Interface

- **HUD**: displays health, ammo, current weapon, and Doomguy face reacting to damage
- **Mini-map**: toggleable overlay showing the current map layout (zoom supported)
- **Main menu**: Start game, Settings, Quit
- **Settings menu**: volume controls (music & SFX), window resolution options
- **Save/Load system**: named save slots accessible from the menu
- **Win / Game Over screens**

---

## Map format

Maps are loaded from files and can also be procedurally generated. The procedural generator builds labyrinthine levels with walls, floors, and ceilings, adjusting density and region layout each run.

Custom maps can be placed in the `src/map/` directory. The engine reads the map, finds all passable regions, and places the player and enemies accordingly.

---

## Save system

The game supports named save slots. From the main menu, players can:

- Create a new save with a custom name
- Load an existing save
- Overwrite or delete saves

Saves store the current map state, player position, health, ammo, and equipped weapon.

---

## Project architecture

```
.
├── include/
│   └── wolf3d.h                # Master header — all structs and prototypes
├── src/
│   ├── main.c
│   ├── init.c / free.c / update.c / draw.c / events.c
│   ├── config.c / controller.c / transition.c / mouse.c
│   ├── cameras/                # Camera bob effect
│   ├── raycasting/             # Ray casting, wall/floor/ceiling rendering, textures
│   ├── player/                 # Player init, movement, update
│   ├── enemies/                # Enemy AI, pathfinding, animations, line of sight
│   ├── weapons/                # Weapon init, draw, update, switch, ammo
│   ├── map/                    # Map loading, procedural generation, regions
│   ├── mini_map/               # Mini-map render, toggle, zoom
│   ├── hud/                    # HUD init, draw, update, Doomguy face
│   ├── flashlight/             # Flashlight + muzzle flash
│   ├── particles/              # Particle system (bullet impact, explosions)
│   ├── sprites/                # Sprite sorting and rendering
│   ├── game/                   # Game state init, reset, events
│   ├── menu/
│   │   ├── main/               # Main menu
│   │   ├── options/            # Settings menu
│   │   ├── saves/              # Save/load menu
│   │   └── win_lose/           # Win/Game Over screens
│   ├── music/                  # Music and SFX management
│   ├── clock/                  # Clock and delta time utilities
│   ├── tools/                  # Generic utility functions
│   ├── backup/                 # Save file serialization
│   ├── window/                 # Window creation and mode handling
│   └── fonts/                  # Font loading
├── assets/
│   ├── images/
│   │   ├── enemies/            # Sprite sheets: soldier, shotguy, imp
│   │   ├── weapons/            # Sprite sheets: fist, pistol, shotgun, super shotgun, chaingun
│   │   ├── hud/                # HUD elements
│   │   ├── particles/          # Particle sprites
│   │   ├── menu/               # Menu backgrounds and buttons
│   │   ├── wall.png / floor.png / ceiling.png
│   │   └── cursor.png / arrow.png
│   ├── sounds/                 # Sound effects
│   ├── music/                  # Background music tracks
│   └── fonts/                  # Game fonts
└── Makefile
```

# Flappy Bird (C++)

A Flappy Bird–style game built with **C++20** and [raylib](https://www.raylib.com/). Pipes scroll in, the bird flaps on a timer you control, and the run gets harder the longer you survive. The project is structured as small classes (`Game`, `Bird`, `Pipe`, `Difficulty`, and others) for learning modern C++ without an engine.

## Features

- **Scaling difficulty** — Pipe speed, gap size, spawn rate, and bird physics ramp smoothly as your score increases, then plateau after ~40 points.
- **Day/night background** — Procedural parallax sky (clouds, hills, ground) with a day → sunset → night → dawn cycle while you are alive.
- **Characters** — Four birds with different looks and physics traits (balanced, heavy, floaty, small hitbox).
- **Customize screen** — Pick a character, name your bird, and preview before you play.
- **Sound** — Synthesized flap and crash effects (no audio files required).
- **High score** — Best run is saved between sessions in your user data folder.

## Requirements

- CMake 3.28+
- A C++20 compiler (Clang or GCC)
- [raylib](https://github.com/raysan5/raylib) installed and visible to CMake

On macOS with Homebrew:

```bash
brew install raylib cmake
```

If CMake cannot find raylib, configure with:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix)"
```

## Build and run

From the repository root:

```bash
cmake -S . -B build
cmake --build build
./build/flappy_bird
```

Faster rebuild after changing only source files:

```bash
cmake --build build && ./build/flappy_bird
```

## Controls

| Context | Keys |
| --- | --- |
| Customize | **← / →** — change character |
| | Type — bird name (up to 14 characters) |
| | **Backspace** — delete character |
| | **Enter** — continue to Ready |
| Ready | **Space** — start round |
| | **C** — customize |
| Playing | **Space** — flap |
| Game over | **R** or **Space** — restart |
| | **C** — customize |
| Any | Close window — quit |

## Characters

| Name | Trait | Notes |
| --- | --- | --- |
| Sunny | Balanced | Default physics |
| Crimson | Heavy & Snappy | Stronger gravity and flap |
| Breeze | Light & Floaty | Lower gravity and gentler flap |
| Pip | Small hitbox | Smaller collision radius |

Difficulty multipliers stack on top of these traits, so each bird stays “heavier” or “lighter” as the game speeds up.

## High score

The best score is stored in a single text file:

- **macOS:** `~/Library/Application Support/FlappyBird/highscore.txt`

Delete that file to reset your record.

## Project layout

```
src/
  main.cpp          Entry point
  Game.cpp/hpp      States, loop, scoring, customize UI
  Bird.cpp/hpp      Physics, drawing, name label
  Pipe.cpp/hpp      Pipe pairs, collision, scrolling
  Difficulty.cpp/hpp  Score → runtime tuning
  Background.cpp/hpp  Parallax + sky cycle
  Character.cpp/hpp   Roster and traits
  SoundEffects.cpp/hpp  Procedural sounds
  HighScore.cpp/hpp    Save/load best score
```


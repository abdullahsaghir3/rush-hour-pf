# Rush Hour Taxi: Midnight Neon City

A 2D taxi game made in C++ with OpenGL/GLUT. Drive through a neon city, pick up waiting passengers, take them to their destination and avoid hitting things on the way.

Code was generated with AI assistance.

## Features

- Choice of two taxis: Yellow (fast) and Red (armored)
- Passenger pick-up and drop-off
- Traffic, pedestrians and obstacles, with score penalties for hits
- 10-second delivery countdown
- Pause and resume
- Auto-drive mode
- Leaderboard with the top 5 scores
- Live score, timer and penalty display
- Instructions, victory and game over screens

## How to play

1. Choose a name and a taxi on the setup screen.
2. Drive to a waiting passenger and press `Space` to pick them up.
3. Follow the destination flag and press `Space` to drop them off.
4. Avoid obstacles, other cars and pedestrians to protect your score.
5. Check the leaderboard to compare your results.

## Requirements

On Ubuntu:

    sudo apt install g++ make freeglut3-dev libfreeimage-dev

## How to run

    make
    ./game

To remove the compiled files and build again:

    make clean
    make

## Controls

- `Space`: pick up or drop a passenger
- `P`: pause
- `M`: menu
- `Enter`: start the game from the setup screen
- `Esc`: return from the setup screen to the main menu
- Mouse: click the on-screen buttons

## Project files

| File | Purpose |
|---|---|
| `game.cpp`, `game.h` | Main game code |
| `drawing.cpp` | Drawing the screens |
| `bonus.cpp`, `bonus.h` | Pause and delivery countdown |
| `util.cpp`, `util.h` | Helper functions |
| `CImg.h` | Image library |
| `Makefile` | Builds the game |

## Troubleshooting

- `CImg.h: No such file or directory`: make sure `CImg.h` is in the project folder.
- `GL/glut.h: No such file or directory`: install `freeglut3-dev`.
- `cannot find -lfreeimage`: install `libfreeimage-dev`.

## What we used

- C++ for the game logic
- OpenGL/GLUT for graphics and input
- Make for building the project

## Made by

- Abdullah Saghir
- Hamza Khalid

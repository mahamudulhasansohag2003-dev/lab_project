# Highway Racer

A small 2D car racing game written in C++ with OpenGL and FreeGLUT. Steer through traffic, avoid the red cars, and try to keep playing as the game gradually gets faster.

## Features

- A scrolling road with three lanes
- Keyboard controls for steering
- Randomly repositioned enemy cars
- Collision detection and a score display
- Increasing traffic speed as your score rises
- Start, game-over, and restart screens

## Requirements

- A C++ compiler such as MinGW-w64 g++
- FreeGLUT development files
- OpenGL and GLU libraries

## Build on Windows (MinGW-w64)

Open a terminal in the folder containing the source file and run:

```bash
g++ orca_share_media1796146157983_7533583015016157845.cpp -o highway_racer.exe -lfreeglut -lopengl32 -lglu32
```

The FreeGLUT headers and libraries must be installed and available to your compiler. If they are in a custom location, add the appropriate `-I` and `-L` options.

## Run

```bash
./highway_racer.exe
```

## Controls

| Key | Action |
| --- | --- |
| Left arrow or `A` | Move left |
| Right arrow or `D` | Move right |
| `Space` | Start or restart after a crash |
| `Esc` | Exit |

The game window is 600 × 800 pixels. Your score increases by 10 each time an enemy car passes. The game ends when your car collides with traffic.

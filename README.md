# Raylib Pong

A classic Pong-style game built with C++ and raylib. Play against a simple CPU-controlled paddle, keep the ball in play, and score by getting it past your opponent.

## Features

- Single-player game against a CPU paddle
- Ball and paddle collision detection
- Score tracking for both sides
- 1280 × 800 game window with a 60 FPS target
- Simple, colorful court rendered with raylib

## Technologies

- C++20
- [raylib](https://www.raylib.com/)
- Visual Studio solution and C++ project

## Controls

| Key | Action |
| --- | --- |
| Up Arrow | Move your paddle up |
| Down Arrow | Move your paddle down |
| Close window / Escape | Quit the game |

## Requirements

- Windows
- Visual Studio with the **Desktop development with C++** workload and a Windows SDK
- raylib installed and configured for the selected project configuration and platform, including its headers, library, and runtime DLLs

The project files do not bundle raylib. Ensure the raylib include and library paths and linker dependencies are available in your Visual Studio setup. The project currently specifies the `v145` platform toolset; use a Visual Studio installation with that toolset, or retarget the project to a toolset installed on your machine.

## Build and run

1. Install Visual Studio and configure raylib for the project.
2. Open [`Pong Game.slnx`](Pong%20Game.slnx) in Visual Studio.
3. Select the `x64` platform and either `Debug` or `Release`.
4. Build the solution using **Build > Build Solution**.
5. Run the `Pong Game` project. Make sure required raylib runtime DLLs are available beside the executable or on `PATH`.

The Visual Studio project and source paths are kept in their existing layout to preserve the solution configuration.

## What I learned

- Structuring a small C++ game with classes for the ball and paddles
- Using raylib to create a window, draw game objects, and read keyboard input
- Updating game state in a frame-based game loop
- Handling collisions and keeping score
- Opening and building a C++ project in Visual Studio

## Future improvements

- Add a start screen, pause menu, and restart option
- Add difficulty settings and more advanced CPU behavior
- Add sound effects and configurable controls
- Improve game-state handling and add tests where practical

## License

This project is available under the MIT License. See [`LICENSE`](LICENSE) for details.

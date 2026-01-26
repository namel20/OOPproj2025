# Pacman Pursuit

A classic Pacman-style game built with C++ and SFML, featuring multiple levels, different ghost types with polymorphic behavior, and challenging gameplay mechanics.

## Overview

Pacman Pursuit is a multi-level arcade game where you control Pacman to collect dots while avoiding ghosts and bombs. The game features three progressively challenging levels, each with unique enemy behaviors and obstacles.

## Features

### Gameplay
- **Three Levels**: Each level introduces new challenges and enemy patterns
- **Multiple Ghost Types**: Five different ghost types (Red, Pink, Purple, Orange, Blue) with unique behaviors
- **Moving Bombs**: Level 3 features two moving bombs that can instantly end the game
- **Score System**: Collect dots to increase your score
- **Death Counter**: Track your deaths (game over after reaching the death limit)

### Technical Features
- **Polymorphism**: Ghosts are implemented using inheritance and virtual functions
- **Object-Oriented Design**: Clean separation of concerns with classes for each game entity
- **SFML Graphics**: Modern 2D graphics rendering
- **Audio Support**: Background music and sound effects

## Ghost Types & Polymorphism

The game demonstrates polymorphism through the `Enemy` base class and its derived classes:

### Base Class: `Enemy`
- Defines common behavior for all ghosts
- Virtual functions for level-specific resets (`resetLevel1()`, `resetLevel2()`, `resetLevel3()`)
- Shared movement logic for different levels
- Each ghost type can override these methods to implement unique behavior

### Derived Classes:
1. **Red Ghost** (`Red`) - Aggressive pursuit behavior
2. **Pink Ghost** (`Pink`) - Strategic positioning
3. **Purple Ghost** (`Purple`) - Random movement patterns
4. **Orange Ghost** (`Orange`) - Defensive positioning
5. **Blue Ghost** (`Blue`) - Patrol behavior

Each ghost type implements its own version of the virtual reset functions, allowing for different starting positions and behaviors per level while maintaining a consistent interface through the base `Enemy` class.

## Project Structure

```
Pacman Pursuit/
├── main.cpp                 # Entry point
├── game.cpp/hpp            # Main game loop and logic
├── Level1.cpp/hpp          # Level 1 implementation
├── Level2.cpp/hpp          # Level 2 implementation
├── Level3.cpp/hpp          # Level 3 implementation
├── LevelManager.cpp/hpp    # Level management system
├── enemy.cpp/hpp           # Base Enemy class
├── red.cpp/hpp             # Red ghost implementation
├── pink.cpp/hpp            # Pink ghost implementation
├── purple.cpp/hpp          # Purple ghost implementation
├── orange.cpp/hpp          # Orange ghost implementation
├── blue.cpp/hpp            # Blue ghost implementation
├── bomb.cpp/hpp            # Moving bomb implementation
├── pacman.cpp/hpp          # Pacman player class
├── dot.cpp/hpp             # Dot collectibles
├── death.cpp/hpp           # Death counter
├── unit.cpp/hpp            # Base unit class for collision
├── music.cpp/hpp           # Audio management
├── assets/                 # Game sprites and images
├── music/                  # Audio files
├── fonts/                  # Font files
└── CMakeLists.txt         # CMake build configuration
```

## Requirements

- **C++ Compiler**: GCC (MinGW) or compatible C++14 compiler
- **SFML**: Version 2.6.1 or compatible
- **CMake**: Version 3.20 or higher (optional, for CMake builds)

## Building & Running

### Method 1: Using g++ (Recommended for Windows)

1. Open the project folder in VSCode
2. Open the terminal and navigate to the project directory
3. Compile using:
   ```bash
   g++ *.cpp -I"C:\mingw_dev_lib\include" -L"C:\mingw_dev_lib\lib" -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio -o main.exe
   ```
   (Adjust the SFML include/library paths based on your installation)

4. Run the game:
   ```bash
   .\main.exe
   ```

### Method 2: Using CMake

1. Create a build directory:
   ```bash
   mkdir build
   cd build
   ```

2. Configure and build:
   ```bash
   cmake .. -DSFML_DIR="path/to/SFML/lib/cmake/SFML"
   cmake --build .
   ```

3. Run the executable:
   ```bash
   .\main.exe  # Windows
   ./main      # Linux/Mac
   ```

## Controls

- **Arrow Keys**: Move Pacman (Up, Down, Left, Right)
- **ESC**: Exit game (may vary by implementation)

## Game Rules

### Level 1
- Basic ghost movement patterns
- Collect all dots to progress

### Level 2
- More complex ghost positioning
- Increased difficulty with strategic ghost placement

### Level 3
- Two moving bombs that patrol the play area
- Bomb1 moves horizontally
- Bomb2 moves vertically
- Collision with any bomb results in instant game over
- 20 dots to collect
- Maximum 10 deaths allowed

## How Ghosts Are Polymorphic

The polymorphism in this game is demonstrated through:

1. **Virtual Functions**: The `Enemy` base class declares virtual functions (`resetLevel1()`, `resetLevel2()`, `resetLevel3()`, `drawEnemy()`) that are overridden by each derived ghost class.

2. **Base Class Pointers**: Ghosts are stored as `Enemy*` pointers in vectors (`std::vector<Enemy*>& enemies`), allowing the game loop to treat all ghosts uniformly.

3. **Dynamic Dispatch**: When calling methods like `enemy->drawEnemy()` or `enemy->resetLevel3()`, the correct derived class implementation is called based on the actual object type.

4. **Runtime Type Identification**: The game uses `dynamic_cast` to identify specific ghost types for collision detection and special behaviors (e.g., `dynamic_cast<Red*>(enemy)`).

5. **Different Implementations**: Each ghost type (Red, Pink, Purple, Orange, Blue) implements the same virtual functions differently, allowing for unique behaviors while maintaining a consistent interface.

## Differences Between Ghost Types

While all ghosts inherit from the same base class and share common movement patterns, they differ in:
- **Starting positions** per level
- **Movement speeds** (can be customized per ghost)
- **Positioning logic** (some ghosts prefer certain areas of the play field)
- **Collision handling** (each type has its own getter method for collision detection)

## Contributing

Feel free to submit issues, fork the repository, and create pull requests for any improvements.

## License

This project is provided as-is for educational purposes.

## Acknowledgments

- Built using SFML (Simple and Fast Multimedia Library)
- Inspired by the classic Pacman arcade game

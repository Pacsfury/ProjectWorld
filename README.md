# ProjectWorld

Creating a game in C++ and Go.

Learning better game dev principles.

## What's the game about

You send troops, you receive troops. Troops from enemies cancel yours. If there are no enemy troops in the arena, you attack the HQ. Destroy the HQ to win.

This is the core gameplay, and new features will be added around this.

## Progress

**Done**:
- Basic HTTP-TCP-UDP Go server
- State machine in C++
- Resource manager
- Basic menu with play button
- Matchmaking http requests (will change to TCP)
- Small server dashboard at `127.0.0.1:9000`

## Requirements

- A C++17 compiler
- CMake 3.21 or newer
- SFML 3.1

The following example uses an installed SFML 3 package. Adjust the
`SFML_DIR` path for your installation.

## Build

```sh
cmake -S . -B build -DSFML_DIR="C:/path/to/SFML/lib/cmake/SFML"
cmake --build build --config Release
```

`SFML_DIR` may also point to the SFML SDK prefix (for example,
`C:/path/to/SFML`) or to its `lib/cmake` directory. CMake will locate
`SFMLConfig.cmake` below those directories.

The executable and required SFML DLLs are copied to the project root.


# AI Snake | Weighted Grid

A C++ and raylib extension of my VGP230 class Snake game. The snake wraps across the edges, eats fruit, grows, and earns points. A gold AI fruit hands control to an automatic player for ten seconds. Orange hotzones are passable but more expensive for the AI, and cyan dots show its last calculated route.

![Human Snake eats the gold AI fruit, takes a cheaper route around a hotzone, collects fruit, and returns to human control](demo.gif)

## Build and run on Windows

Install CMake, a C++17 compiler (Visual Studio's **Desktop development with C++** workload is one option), and [raylib](https://www.raylib.com/). If using vcpkg, install raylib and run these commands from this repository in PowerShell. Set `VCPKG_ROOT` to your vcpkg folder first.

```powershell
& "$env:VCPKG_ROOT\vcpkg.exe" install raylib:x64-windows
cmake -S . -B build -A x64 "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
.\build\Release\AISnake.exe
ctest --test-dir build -C Release --output-on-failure
```

If you already have the raylib Windows installer with w64devkit, this is the direct build used on my MSI. Adjust `$kit` if raylib is installed elsewhere.

```powershell
$kit = 'C:\raylib\w64devkit'
& "$kit\bin\g++.exe" -std=c++17 -O2 -I "$kit\include" main.cpp Snake.cpp Pathfinding.cpp Display.cpp -L "$kit\lib" -lraylib -lopengl32 -lgdi32 -lwinmm -o AISnake.exe
.\AISnake.exe

& "$kit\bin\g++.exe" -std=c++17 -O2 -I "$kit\include" tests.cpp Snake.cpp Pathfinding.cpp -L "$kit\lib" -lraylib -lopengl32 -lgdi32 -lwinmm -o SnakeTests.exe
.\SnakeTests.exe
```

## Play

| Key | Action |
| --- | --- |
| Arrow keys | Start moving and steer; no instant reversal |
| Space | Pause or resume, including the AI countdown |
| R | Restart at the current grid size |
| 1 / 2 / 3 | Start a 9×7, 11×8, or 17×12 board |
| F1 | Set up a repeatable AI and weighted-route demo; press Right |
| F2 | Demonstrate safe fallback and replanning when a fruit is surrounded |
| Esc | Quit |

The red fruit and gold AI fruit both award one point and grow the snake. The gold fruit gives Dijkstra control immediately. If another gold fruit is collected, the countdown starts at ten again. Arrow keys are ignored during AI control. When time runs out, the snake keeps its score, body, position, and last heading. Hotzones do not affect human movement speed or scoring.

## How the path works

Dijkstra keeps a best known cost and previous cell for each grid location. It starts at the head with cost 0, repeatedly picks the unvisited cell with the smallest known cost, and checks the four wraparound neighbors. Entering a cell adds its cost (1 to 5); the head's starting cell costs nothing. The first move cannot reverse direction. All current body cells, including the tail, are blocked for route planning.

The previous cells give the route back from the target. The AI follows only the first step and recalculates before its next move. It normally targets the red fruit. If there is no route it takes a legal safe step and tries again next move. If the tail leaves its cell on that step, it may be used for that fallback, but never for a planned route. With no legal move, the game ends normally.

F1 starts with a fixed layout. After the power fruit, the fewest-step path is **4 moves, cost 16**. The route actually chosen is **9 moves, cost 13**. The test program checks those routes, timer refresh and expiry, fruit respawns, three grid sizes, collision, and the unreachable-target fallback.

## Source files and credits

- `Snake.cpp`: game rules, growth, and timer.
- `Pathfinding.cpp`: Dijkstra and route reconstruction.
- `Display.cpp`: raylib drawing, input, and demo recording.
- `tests.cpp`: repeatable gameplay checks.
- Based on the VGP230 class Snake exercise taught by Amir Jahanlou.
- Graphics are drawn with [raylib](https://github.com/raysan5/raylib) (zlib license). There are no external art or audio assets.

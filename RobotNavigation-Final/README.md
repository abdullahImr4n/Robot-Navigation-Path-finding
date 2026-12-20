# Autonomous Robot Navigation and Path Planning System

## Overview

This C++ and SFML simulator plans a low-cost route for a robot on a weighted grid. Users can place walls, change terrain costs, move the endpoints and watch Dijkstra's algorithm explore the map. The robot follows the resulting route in either an isometric or a top-down view.

## Technology

- C++17 and CMake
- SFML 2.6.1 for the graphical interface
- Manually implemented linked list, graph, binary min-heap, binary search tree and trie
- Plain-text file input and output

Application storage uses arrays and pointers without STL containers. SFML may use the standard library internally.

## Features

- Interactive walls, terrain, start and goal tools
- Three map presets and prefix search for preset names
- Animated Dijkstra search and robot movement
- Pause, resume, reset, telemetry and hover effects
- Isometric and 2D view switching
- Save and load maps, and export the calculated route

## Data structures and algorithms

| Structure | Purpose |
|---|---|
| `RouteList` | Linked list stores route cells in travel order |
| `GridGraph` | Adjacency lists store valid weighted moves |
| `MinHeap` | Selects the lowest tentative distance |
| `MapTree` | Binary search tree looks up preset names by ID |
| `NameTrie` | Trie finds presets by name prefix |

Dijkstra uses the graph and heap to calculate a minimum-cost route. The linked list stores the reconstructed route.

## How it works

1. Select a preset or edit the grid.
2. Run the route planner.
3. The graph is built and Dijkstra explores the lowest-cost available cell.
4. The route is reconstructed and the robot moves along it.
5. Save the map or export the route if needed.

## Run on Windows

Open `run-windows/START-HERE.txt` for the packaged executable instructions. Extract the submission ZIP first. Keep the three SFML DLLs beside `RobotNavigation3D.exe`.

## Build from source

Install Visual Studio Community with **Desktop development with C++**, Git and CMake 3.20 or newer. The first configuration downloads SFML.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\RobotNavigation3D.exe
```

For Ninja, omit `-A x64` and run `build\RobotNavigation3D.exe`.

## Input and output

Choose a tool and click a cell. Normal terrain costs 1 to enter, expensive terrain costs 5, and walls cannot be entered. Use the view buttons or V to switch views. Space runs or pauses, R resets, and 1–4 select edit tools.

**Save map** writes `navigation_map.txt` in the working directory. **Load map** reads and validates that file. **Export route** writes `navigation_route.txt` after a route has been found. These buttons overwrite files with the same names in that directory.

The map file contains a format identifier, version, dimensions, start and goal IDs, and one integer per cell. The route file contains total cost, steps and a list of column, row and entry cost values.

## Screenshots

![Isometric route](dashboard-preview.png)

![Top-down route](dashboard-2d.png)

## Testing and performance

Run CTest as shown above. Tests cover structures, weighted and blocked routes, view coordinates and file round trips. Dijkstra has worst-case time complexity O((V + E) log V) with the indexed heap, using O(V + E) storage. Map file operations take O(V) time and route export takes O(L), where L is the route length.

## Code highlights

- `src/structures.h` contains the five manual data structures.
- `src/simulator.h` contains Dijkstra's search and animation state.
- `src/file_store.h` validates and saves map files.
- `src/dashboard.h` draws the interface.
- `src/controls.h` handles input and file buttons.
- `src/layout.h` maps grid coordinates to screen coordinates.
- `src/main.cpp` runs the application loop.

## Future improvements

Possible extensions include multiple robots, diagonal movement and additional pathfinding algorithms.

## Additional documentation

- [Project documentation](docs/Project-Documentation.md)
- [Formal report (PDF)](docs/Project-Report.pdf)
- [Editable report (Word)](docs/Project-Report.docx)
- [Presentation (PowerPoint)](docs/Project-Presentation.pptx)
- [Group details and contributions](docs/Group-Details.md)
- On Windows run build.bat or build.ps1 after installing CMake, Git and Visual Studio C++ tools.
- [Example route output](docs/example-route.txt)



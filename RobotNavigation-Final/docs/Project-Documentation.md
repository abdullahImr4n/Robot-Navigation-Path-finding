# Autonomous Robot Navigation and Path Planning System

## Problem statement

> A robot must find a minimum-cost route across a grid from start to goal while avoiding walls. The simulator should make the search and the effect of expensive terrain visible.

## Measurable objectives

1. Implement five data structures without STL containers, including one linear structure.
2. Find a minimum-cost route using Dijkstra with O((V + E) log V) worst-case time.
3. Provide an SFML interface with top-down and isometric views.
4. Save and reload maps and export a calculated route.
5. Verify structures, simulation, view coordinates and file handling in four test suites.

## Overview

The simulator finds a minimum-cost path for a robot across a grid. Walls block movement and terrain increases the cost of entering a cell. The interface makes the search visible so users can explore how the algorithm responds to changes.

## Technology

| Component | Choice |
|---|---|
| Language | C++17 |
| Graphics | SFML 2.6.1 |
| Build | CMake |
| Algorithm | Dijkstra's shortest-path algorithm |
| Storage | Fixed arrays and manually allocated nodes |
| Files | Validated plain-text maps and route exports |

## Features

- Edit walls, terrain, start and goal cells.
- Switch between isometric and top-down views.
- Animate search and robot movement, pause or resume, and inspect route statistics.
- Choose one of three presets or find a preset by name prefix.
- Save and reload a map or export a calculated route.

## Data structures and their roles

| Structure | Role and reason |
|---|---|
| Singly linked list | Stores the reconstructed route in order. Prepending each predecessor builds the route from goal to start. |
| Graph | Each traversable cell is a vertex. Adjacency lists hold valid four-direction moves and their entry costs. |
| Binary min-heap | Retrieves the cell with the smallest tentative distance. A position array supports decreasing an existing priority. |
| Binary search tree | Looks up a map preset's name by numeric ID. |
| Trie | Finds a preset from a case-insensitive letter prefix. |

The linked list is linear. The graph, heap, search tree and trie are non-linear structures. All five are implemented in `src/structures.h` without STL containers.

## Workflow

1. The user chooses a map or edits cells.
2. The simulator builds the weighted graph from the grid.
3. Dijkstra removes the lowest-cost tentative cell from the heap and checks its neighbors.
4. A cheaper distance updates the neighbor's predecessor and heap priority.
5. Reaching the goal reconstructs a linked route. The robot follows it.
6. The interface displays visited cells, route steps and total cost.

## File handling

**Save map** writes `navigation_map.txt` in the working directory. **Load map** validates the format, dimensions, endpoints and cell costs before applying the map. A failed load leaves the current map unchanged. **Export route** writes `navigation_route.txt` after a route is found.

The buttons overwrite files with the same names in the working directory. When launching the EXE from Explorer, keep the folder writable. When launching from a terminal, files are written to the terminal's current directory.

The map begins with `ROBOT_NAV_MAP 1`, followed by columns, rows, start ID, goal ID and all cell weights in row order. Cell IDs are `row * COLS + column`. Weights are 0 for a wall, 1 for normal and 5 for expensive terrain.

The route export begins with `ROBOT_NAV_ROUTE 1` and includes total cost, steps, and one column/row/entry-cost record per route cell. The start has entry cost 0.

## Sample output

![Isometric route and controls](../dashboard-preview.png)

![Top-down route](../dashboard-2d.png)

See [example-route.txt](example-route.txt) for an actual exported route and [example-map.txt](example-map.txt) for its input map.

## Performance

Let V be the number of cells, E the number of valid directed edges, L the route length, P the number of presets and T the total number of preset-name letters.

| Operation | Time |
|---|---|
| Build adjacency lists | O(V + E) |
| Dijkstra with indexed binary heap | O((V + E) log V) |
| Heap insert, decrease-key or removal | O(log V) |
| Reconstruct route | O(L) |
| Search preset BST | O(h), where h is tree height |
| Search trie prefix | O(prefix length) |
| Save or load map | O(V) |
| Export route | O(L) |

Graph and search storage is O(V + E). The route list uses O(L), and the preset trie uses O(T) nodes. The BST uses O(P) nodes. Each grid cell has at most four outgoing edges.

## Testing

CTest runs structure, simulation, view-coordinate and file tests. The simulation tests include a cheaper weighted detour, pause, arrival and an unreachable goal. File tests cover a round trip, invalid input and route export.

Run `ctest --test-dir build -C Release --output-on-failure` after building.

## Code highlights

The search relaxes each outgoing edge in `src/simulator.h`:

```cpp
for (const GridGraph::Edge* edge = graph.firstEdge(u); edge; edge = edge->next) {
    int v = edge->to;
    if (closed[v]) continue;
    int candidate = distance[u] + edge->cost;
    if (candidate < distance[v]) {
        distance[v] = candidate;
        previous[v] = u;
        heap.offer(v, candidate);
        queued[v] = true;
    }
}
```

The file loader checks all values before changing the active simulation. See `src/file_store.h`.

## Future improvements

Possible extensions include multiple robots, diagonal moves and comparison with A* or BFS on uniform-cost maps.

## Source layout

```text
src/
  main.cpp          application loop
  controls.h        keyboard and mouse actions
  dashboard.h       rendering and hover effects
  layout.h          screen coordinates and button areas
  simulator.h       search and robot state
  structures.h      five manual data structures
  file_store.h      map and route files
tests/              automated tests
docs/               documentation and examples
run-windows/        executable and SFML DLLs
```

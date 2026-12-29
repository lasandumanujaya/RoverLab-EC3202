# RoverLab · EC3202

A C++17 mini project for Data Structures and Algorithms. A rover visits waypoints in order on a 5 × 5 grid. Each step shows how a linked list, a queue, a binary search tree and a stack work together when the rover encounters an obstacle.

[Project report](REPORT.md) · [Movement logic](engine.cpp) · [Breadth-first search](PathFinder.h)

## Run the project

**Browser** — Download and extract the [repository ZIP](https://github.com/lasandumanujaya/RoverLab-EC3202/archive/refs/heads/main.zip), then open `index.html`. The page includes the compiled C++ engine and runs offline.

**Terminal** — From the repository root, use a C++17 compiler.

```sh
g++ -std=c++17 -Wall -Wextra main.cpp engine.cpp -o rover
./rover
```

**GitHub Codespaces** — Run `node server.js`, then open port **8080** in the Ports tab. This serves the same browser page.

## One-minute demo

| Browser | Terminal | What to watch |
| --- | --- | --- |
| Load demo | 7 | The route is 1 → 3 → 13 → 15 → 25. Three sensor readings are queued. |
| Step twice | 5, 5 | The rover uses 75 cm and 35 cm to move to cells 2 and 3. |
| Step once | 5 | At 12 cm, the rover stops at 3. Cell 8 enters the obstacle tree. The stack stays at 1 → 2 → 3. |
| Run | 8 | The rover takes a detour to 13, then visits 15 and finishes at 25. |
| Backtrack | 6 | The rover returns to 20. Its target is 25 again. |

## Try your own route

1. Clear the grid. In **Waypoints** mode, select cell 5. The rover starts at cell 1.
2. In **Obstacles** mode, select cell 2. The first move on the new path is **1 → 6**.
3. Queue a reading of **20 cm** and press **Step**. Cell 6 becomes blocked, so the rover has no exit. Remove either obstacle and try again.

The rover uses one queued reading when a step is possible. **0–20 cm** stops it. **21–999 cm** allows a normal move. With an empty queue, it follows the planned path. Editing the waypoint list restarts movement at cell 1 and keeps the map and queued readings.

## Read the code

| File | Role |
| --- | --- |
| [RouteList.h](RouteList.h) | Singly linked list of required stops |
| [SensorQueue.h](SensorQueue.h) | Circular FIFO queue for readings and a separate queue for BFS |
| [ObstacleTree.h](ObstacleTree.h) | Binary search tree of blocked cells, displayed in sorted order |
| [MovementStack.h](MovementStack.h) | Stack of visited cells and waypoint indices for backtracking |
| [PathFinder.h](PathFinder.h) | Shortest path to the current waypoint |
| [engine.cpp](engine.cpp) | Applies commands and exposes the rover state to both interfaces |
| [main.cpp](main.cpp) and [index.html](index.html) | Terminal menu and browser interface |

## Editing the project

Edit the interface directly in `index.html`. Its first script holds the compiled engine. The second script handles the controls and grid.

After changing the C++ engine or its headers, run `python3 build.py` with Zig 0.13 on PATH, or Clang with `wasm-ld`. This refreshes the engine inside `index.html` and preserves your interface edits. The terminal and browser use the same C++ source.

The [report](REPORT.md#reproducible-checks) includes four short checks you can run by hand.

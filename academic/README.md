# RoverLab — academic console version

The same 5×5 navigation idea, with a smaller C++ console program for the viva.

Run from the repository root:

```sh
g++ -std=c++17 academic/main.cpp -o rover-academic
./rover-academic
```

- Member 1: `RouteList.h` and the standard FIFO queue in `main.cpp`.
- Member 2: `ObstacleTree.h` and the standard LIFO stack in `main.cpp`.
- Member 3: `PathFinder.h` (BFS) and the move function in `Navigation.h` and menu in `main.cpp`.

Try adding waypoint 3, queuing sensor readings 75 and 12, and selecting Move three times. The rover moves to 2, detects an obstacle at 3, then reports no path to the blocked target. For a detour example, start a fresh run, add waypoint 5 and obstacle 2, then move repeatedly. BFS takes the shortest available route around 2. Backtrack undoes one successful move and restores the waypoint index; it does not undo the obstacle map or consumed readings.

Start at cell 1; IDs 1–25 run in row order. Move consumes the oldest sensor reading, if any. A reading of 20 cm or less stops the rover and maps the next cell (except the protected start). Obstacles are insert/search only, route editing is append only, and a new waypoint resets the movement history. The console deliberately omits speed modes, obstacle deletion, automatic running, and graphical visualizations. Restart the console to clear all data. The separate full GUI at the repository root keeps its existing C++ engine and behavior.

The linked list and BST are implemented using pointers and classes. Queue and stack use the C++ standard library. BFS also uses a queue.

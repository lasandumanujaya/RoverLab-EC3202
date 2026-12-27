# Rover Lab · EC3202

[Run the live demo](https://roverlab-ec3202.azurewebsites.net/)

Rover Lab is an interactive 5×5 navigation simulator. Watch the linked list, queue, BST and stack update as the rover follows waypoints and reacts to sensor readings.

Open **index.html** in Chrome, Edge or Firefox. It works offline with the compiled C++ engine embedded in the page. Refreshing restores the demo. Route and sensor data live in each browser tab.

## Simple academic version

For viva practice, use the [academic console version](academic/README.md). It keeps Linked List, Queue, Stack, BST and BFS, with fewer features and no WebAssembly. The full GUI remains unchanged.

## A one-minute demonstration

1. Select **Load Demo** and **Run route**. Watch the queue consume 75, 35 and 12 cm in that order. The rover moves to cell 2, slows at 3 and stops before 8. The BST now includes 8. The stack still ends at 3.
2. Select **Run route** again. BFS finds a detour via 4, 5, 10, 15 and 14 to reach waypoint 13. The rover must still visit 15 after 13 to respect the list order. It finishes at 25.
3. Select **Backtrack**. The stack drops 25 and restores cell 20 with 25 as its target.
4. Select **Clear map**. Add 25 in Waypoints mode. In Obstacles mode tap 2 and 6. The rover has no exit from 1. Remove either cone to reopen the path.

## What runs where

- **RouteList.h** implements the singly linked list for waypoints (append, remove, traverse).
- **SensorQueue.h** implements the circular FIFO queue.
- **ObstacleTree.h** implements the BST (insert, search, delete, inorder).
- **MovementStack.h** implements the LIFO movement history.
- **PathFinder.h** implements BFS using the queue. Each grid edge costs one move; waypoint order stays fixed.
- **Grid.h** defines the 5×5 grid and capacities.
- **engine.cpp** brings these parts together and exposes state to the interface. **engine.h** defines the operation and result names. Start with the individual headers before reading the controller.
- **main.cpp** provides the console UI. Use 9 to load the example, 10 twice to run it, 7 to go back and 11 to exit.
- **ui.html** draws the controls, grid and structures. It calls the C++ functions command and readState through WebAssembly. The generated **index.html** includes this engine. Use the template for edits.
- **server.js** and **package.json** serve the page on Azure App Service. Run `node server.js` locally at http://localhost:8080. No database or external assets are needed.

## Rules and limits

Grid IDs run from 1 to 25 in row order. Waypoints use IDs instead of free-text names. Node pools have one slot per ID. Cell 1 is fixed. Editing the route restarts movement but keeps queued sensor data and obstacles. The restart arrow clears the queue and history but keeps the map. Backtrack reverses movement only. It does not undo sensor consumption or obstacle detection.

A step uses one queued reading if present. Process evaluates the next cell without moving. A reading of 0–20 cm stops the rover, 21–50 slows it, and 51–999 is safe. Cells still in history cannot become obstacles. If a danger reading points to one of them the rover stops without placing a cone. Up to 32 readings and 625 history entries fit. A blocked target must be cleared or removed. Distances are simulated.

## Rebuild and check

Use a C++17 compiler for the terminal application.

```sh
g++ -std=c++17 -Wall -Wextra main.cpp engine.cpp -o rover
./rover
```

For the GUI use Python 3 and Zig 0.13 on PATH, or set ZIG to the Zig executable. The script also accepts clang++ with wasm-ld on PATH. Run `python3 build.py` after editing ui.html or the C++ engine.

Optional checks from this directory on Linux with g++, Node.js and Playwright installed

```sh
sh qa/test.sh
g++ -std=c++17 qa/reference.cpp engine.cpp -o qa/reference
node qa/parity.cjs
node qa/ui.cjs
```

For the UI checks, install Playwright Chromium or set CHROMIUM_PATH to your Chromium executable. To deploy a rebuilt copy to a Node.js web app, put only index.html, package.json and server.js in the root of the deployment ZIP.

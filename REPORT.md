# RoverLab · Robot navigation on a 5 × 5 grid

**EC3202 · Data Structures and Algorithms · Mini-project report**

## Problem and scope

How can a rover reach a sequence of destinations when it discovers an obstacle halfway through a trip? RoverLab simulates this problem on 25 cells numbered left to right, row by row. The rover starts at cell 1. Each horizontal or vertical move costs one step. The user sets the waypoint order and can supply simulated distance readings.

## How a move works

The [console](main.cpp) and [browser](index.html) share a [C++ engine](engine.cpp). The **route** records required stops, the **path** shows how to reach the next stop, and the **history** records the moves already made.

| Structure | Purpose |
| --- | --- |
| [Singly linked list](RouteList.h) | Keeps waypoints in the order chosen by the user. |
| [Circular queue](SensorQueue.h) | Holds distance readings until a step uses the oldest one. |
| [Binary search tree](ObstacleTree.h) | Stores blocked cell IDs. An inorder traversal lists them in ascending order. |
| [Stack](MovementStack.h) | Saves the cell and next waypoint index after each successful move. |

The grid has a known size, so fixed arrays provide storage for the list and tree nodes. The list follows `next` pointers. The tree follows `left` and `right` pointers. Each structure can use the same cell ID independently.

[Breadth-first search](PathFinder.h) uses a **second, temporary queue** of cell IDs. It explores neighbours in the order right, down, left, up, skipping invalid, discovered and blocked cells. The first discovery of a cell records its predecessor in `parent[]`. Because the queue visits cells in increasing distance, the first path to the target uses the fewest moves. Following parents backwards and reversing the result gives the path in travel order.

**Step** checks whether a next cell exists before consuming a reading. At 0–20 cm, the rover stops and marks that cell as blocked. A cell still in the movement history stays protected, so the rover stops without marking it. At 21–999 cm, or with an empty queue, the rover moves one cell. The engine then plans again for the active waypoint.

## Demonstration

Load the demo to set the route to `1 → 3 → 13 → 15 → 25` and block cells 7, 9, 17 and 21.

| Action | Reading | Rover position | Target | What changes |
| --- | --- | --- | --- | --- |
| Step 1 | 75 cm | 2 | 3 | Push cell 2 onto the stack. |
| Step 2 | 35 cm | 3 | 13 | Advance the target. The path becomes `3 → 8 → 13`. |
| Step 3 | 12 cm | 3 | 13 | Insert 8 into the tree. The stack stays at `1 → 2 → 3`. |
| Run | Empty queue | 25 | Complete | Follow the detour and finish the route. |
| Backtrack | — | 20 | 25 | Pop the last entry. Cell 8 remains blocked. |

The detour is `3 → 4 → 5 → 10 → 15 → 14 → 13`. The first visit to 15 occurs while 13 is the target. Only after reaching 13 can the rover complete waypoint 15, so it continues through `14 → 15 → 20 → 25`.

### Why the rover visits cell 15 twice

The map below shows the next path immediately after the third reading. The rover is at **3**, the target is **13**, and each **×** is a blocked cell.

```text
  1     2    [3] →  4  →  5
                          ↓
  6     ×     ×     ×    10
                          ↓
 11    12   [13] ← 14  ← 15

 16     ×    18    19    20

  ×    22    23    24    25
```

At cell 15 the stack first stores `(15, 2)` because route index 2 points to 13. On the second visit it stores `(15, 4)` because index 4 points to 25. This is why backtracking needs both the cell and the target index.

## Complexity and limits

For *W* waypoints, list lookup, insertion with duplicate checking, and removal take O(W) worst-case time. Queue and stack pushes and pops take O(1). Checking whether a cell occurs in *H* history entries takes O(H).

For *B* obstacles and tree height *h* measured in levels, a tree lookup, insertion or deletion takes O(h) for a nonempty tree. A skewed tree can reach height *B*. For *V* cells and *E* connections, BFS uses O(V) auxiliary space. Including obstacle lookups, planning takes O(V + E(1 + h)) time in the worst case.

The [fixed capacities](Grid.h) allow 32 pending readings and 625 history entries. Planning covers one waypoint at a time. An unreachable target requires the user to change the map or route.

## Reproducible checks

Start each check with **Clear**.

| Setup and action | Expected result |
| --- | --- |
| Add waypoint 3, queue 20 cm, then Step. | Stay at 1 and block 2. |
| Add waypoint 3, queue 21 cm, then Step. | Move to 2 and consume the reading. |
| Add waypoint 3, block 2 and 6, queue 75 cm, then Step. | No path exists. The reading remains queued. |
| Add waypoint 3, Step twice, then Backtrack. | Return to 2 with 3 as the target again. |

### Verification results

All four checks above passed in the console. The [automated checks used for this build](https://github.com/lasandumanujaya/RoverLab-EC3202/tree/688ef43aed5d77cf4559c8e7cf5968f0a4986abe/qa) also passed with address and undefined-behaviour sanitizers enabled for the C++ tests. The native and WebAssembly builds returned identical states for 10,000 commands. Chromium tests covered seven viewport sizes from 320 to 1440 pixels wide, with the full interaction sequence at 390 and 1440 pixels.

#pragma once

// The console and the browser use the same numbered operations and results.
enum Operation {
    Reset, AddWaypoint, RemoveWaypoint, Enqueue, ToggleObstacle, Step, Backtrack, Demo
};

enum Result {
    Success, Moved, ObstacleDetected, Complete, NoPath, Invalid, ProtectedCell,
    NoHistory, Backtracked
};

enum StateKey {
    Current, RouteLength, RouteCell, QueueLength, Reading, HistoryLength,
    HistoryCell, IsObstacle, TreeSize, SortedObstacle, Target, NextCell,
    LastDistance, TargetIndex, PathLength, PathCell
};

extern "C" int command(int op, int arg = 0);
extern "C" int readState(int key, int index = 0);

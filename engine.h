#ifndef ROBOT_ENGINE_H
#define ROBOT_ENGINE_H

enum Operation {
    Reset, AddWaypoint, RemoveWaypoint, Enqueue, ProcessSensor,
    ToggleObstacle, Step, Backtrack, Restart, Demo
};

enum StateKey {
    Current, RouteLength, RouteCell, QueueLength, Reading, HistoryLength,
    HistoryCell, IsObstacle, TreeRoot, LeftChild, RightChild, TreeSize,
    SortedObstacle, Target, NextCell, LastDistance, BlockedCell, TargetIndex,
    PathLength, PathCell
};

enum Result {
    Success, Moved, MovedSlowly, ObstacleDetected, Safe, Caution, Complete,
    NoPath, EmptyQueue, NoHistory, DuplicateWaypoint, InvalidValue,
    CapacityReached, ProtectedCell, MissingWaypoint, Backtracked
};

extern "C" int command(int op, int arg = 0);
extern "C" int readState(int key, int index = 0);

#endif

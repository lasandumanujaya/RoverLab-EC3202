#include "../engine.h"
#include "../Grid.h"
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

// Each list has a length key followed by a key for its entries.
vector<int> values(int lengthKey) {
    vector<int> result;
    for (int i = 0; i < readState(lengthKey); ++i)
        result.push_back(readState(lengthKey + 1, i));
    return result;
}

void demoRoute() {
    command(Demo);
    assert(values(RouteLength) == vector<int>({1, 3, 13, 15, 25}));
    assert(values(PathLength) == vector<int>({1, 2, 3}));
    assert(command(Step) == Moved && readState(LastDistance) == 75);
    assert(command(Step) == Moved && readState(LastDistance) == 35);
    assert(readState(Target) == 13 && readState(NextCell) == 8);
    assert(command(Step) == ObstacleDetected && readState(LastDistance) == 12);
    assert(values(HistoryLength) == vector<int>({1, 2, 3}));
    assert(values(TreeSize) == vector<int>({7, 8, 9, 17, 21}));
    assert(values(PathLength) == vector<int>({3, 4, 5, 10, 15, 14, 13}));

    // Passing 15 on the way to 13 does not complete the later waypoint.
    for (int cell : {4, 5, 10, 15, 14, 13, 14, 15, 20, 25})
        assert(command(Step) == Moved && readState(Current) == cell);
    assert(command(Step) == Complete && readState(Target) == 0);
    assert(command(Backtrack) == Backtracked && readState(Current) == 20);
    assert(readState(Target) == 25 && readState(IsObstacle, 8));
    assert(readState(QueueLength) == 0);
}

void sensorBoundary() {
    command(Reset);
    command(AddWaypoint, 3);
    for (int cm : {20, 21, 0}) assert(command(Enqueue, cm) == Success);
    assert(command(Step) == ObstacleDetected && readState(IsObstacle, 2));
    assert(command(Step) == Moved && readState(Current) == 6);
    assert(command(Step) == ObstacleDetected && readState(IsObstacle, 7));
    assert(command(Backtrack) == Backtracked && readState(Target) == 3);
    assert(command(Step) == Moved && readState(Current) == 6);
    command(Enqueue, 99);
    command(RemoveWaypoint, 3);
    assert(readState(Current) == 1 && readState(QueueLength) == 1);
    assert(values(TreeSize) == vector<int>({2, 7}));

    // Cell 2 was crossed earlier. Stop without blocking the way back.
    command(Reset);
    command(AddWaypoint, 3);
    command(AddWaypoint, 2);
    command(Step);
    command(Step);
    command(Enqueue, 0);
    assert(command(Step) == ProtectedCell && !readState(IsObstacle, 2));
    assert(readState(Current) == 3 && readState(QueueLength) == 0);
}

void blockedRoute() {
    command(Reset);
    assert(command(Backtrack) == NoHistory);
    assert(command(ToggleObstacle, 1) == ProtectedCell);
    command(AddWaypoint, 25);
    command(ToggleObstacle, 2);
    command(ToggleObstacle, 6);
    command(Enqueue, 999);
    assert(command(Step) == NoPath && readState(QueueLength) == 1);
    assert(values(PathLength) == vector<int>({1}));
    command(ToggleObstacle, 2);
    assert(command(Step) == Moved && readState(Current) == 2);
    assert(command(ToggleObstacle, 2) == ProtectedCell);
    command(Demo);
    command(ToggleObstacle, 17);  // Delete a BST node with two children.
    assert(values(TreeSize) == vector<int>({7, 9, 21}));
}

void limits() {
    command(Reset);
    assert(command(AddWaypoint, 26) == Invalid);
    assert(command(Enqueue, -1) == Invalid && command(Enqueue, 1000) == Invalid);
    for (int i = 2; i <= Cells; ++i) assert(command(AddWaypoint, i) == Success);
    assert(command(AddWaypoint, 25) == Invalid);
    for (int i = 0; i < QueueCapacity; ++i) command(Enqueue, 21 + i);
    assert(command(Enqueue, 42) == Invalid);
    command(Step);
    assert(command(Enqueue, 42) == Success);
    assert(readState(Reading, 0) == 22 && readState(Reading, QueueCapacity - 1) == 42);
}

int main() {
    demoRoute();
    sensorBoundary();
    blockedRoute();
    limits();
    cout << "Route, sensor, obstacle and capacity checks passed.\n";
}

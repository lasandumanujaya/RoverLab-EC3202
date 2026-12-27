#pragma once
#include <stack>
#include "RouteList.h"
#include "PathFinder.h"

class Position {
public:
    int cell;
    int targetIndex;
};

inline void move(RouteList& route, ObstacleTree& tree,
          std::queue<int>& sensors, std::stack<Position>& history) {
    Position current = history.top();
    int target = route.at(current.targetIndex);
    if (!target) {
        std::cout << "Route complete.\n";
        return;
    }

    int next = nextStep(current.cell, target, tree);
    if (!next) {
        std::cout << "No path available.\n";
        return;
    }

    if (!sensors.empty()) {
        int distance = sensors.front();
        sensors.pop();
        std::cout << "Sensor: " << distance << " cm\n";
        if (distance <= 20) {
            if (next != 1) tree.add(next);
            std::cout << "Obstacle detected at " << next << ". Move blocked.\n";
            return;
        }
    }

    if (next == target) current.targetIndex++;
    history.push({next, current.targetIndex});
    std::cout << "Moved to " << next << "\n";
}


#include "../engine.h"
#include "../Grid.h"
#include <iostream>
#include <random>

// Emit reproducible actions and the full C++ state after each one.
int main() {
    std::mt19937 random(3202);
    int ops[] = {AddWaypoint, RemoveWaypoint, Enqueue, ToggleObstacle, Step, Step, Backtrack};
    for (int i = 0; i < 10000; ++i) {
        int op = i % 100 == 0 ? Demo : ops[random() % 7];
        int arg = random() % (op == Enqueue ? 120 : 27);
        std::cout << op << ' ' << arg << ' ' << command(op, arg);
        for (int key = Current; key <= PathCell; ++key) {
            int count = 1;
            if (key == IsObstacle) count = Cells + 1;
            if (key == RouteCell || key == Reading || key == HistoryCell ||
                key == SortedObstacle || key == PathCell) count = readState(key - 1);
            for (int j = 0; j < count; ++j) std::cout << ' ' << readState(key, j);
        }
        std::cout << '\n';
    }
}

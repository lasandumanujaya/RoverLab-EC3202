#pragma once
#include "ObstacleTree.h"
#include "SensorQueue.h"

class Path {
    int cells[Cells];

public:
    int length;

    // BFS finds the fewest moves from the current cell to the next waypoint.
    void plan(int start, int goal, const ObstacleTree& obstacles) {
        cells[0] = start;
        length = 1;
        if (!goal) return;

        int parent[Cells + 1] = {};  // Zero means undiscovered.
        Queue q;
        q.push(start);
        parent[start] = start;

        while (q.length && !parent[goal]) {
            int cell = q.pop();
            int neighbours[] = {
                cell % Width != 0 ? cell + 1 : 0,
                cell + Width,
                cell % Width != 1 ? cell - 1 : 0,
                cell - Width
            };
            for (int next : neighbours) {
                if (!validCell(next) || parent[next] || obstacles.contains(next)) continue;
                parent[next] = cell;
                q.push(next);
            }
        }

        if (!parent[goal]) return;
        // Follow parents backwards, then copy the path in travel order.
        int reverse[Cells], n = 0;
        for (int cell = goal; cell != start; cell = parent[cell])
            reverse[n++] = cell;
        while (n) cells[length++] = reverse[--n];
    }

    int at(int i) const { return i >= 0 && i < length ? cells[i] : 0; }
};

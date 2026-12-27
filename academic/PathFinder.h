#pragma once
#include <queue>
#include "ObstacleTree.h"

bool validCell(int id) {
    return id >= 1 && id <= 25;
}

int nextStep(int start, int goal, const ObstacleTree& tree) {
    int parent[26] = {};
    std::queue<int> q;
    q.push(start);
    parent[start] = start;

    while (!q.empty() && !parent[goal]) {
        int cell = q.front();
        q.pop();
        int neighbours[] = {
            cell % 5 != 0 ? cell + 1 : 0,
            cell + 5,
            cell % 5 != 1 ? cell - 1 : 0,
            cell - 5
        };

        for (int next : neighbours) {
            if (!validCell(next) || parent[next] || tree.check(next))
                continue;
            parent[next] = cell;
            q.push(next);
        }
    }

    if (!parent[goal]) return 0;

    int cell = goal;
    while (parent[cell] != start) cell = parent[cell];
    return cell;
}

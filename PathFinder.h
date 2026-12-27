#pragma once
#include "RouteList.h"
#include "ObstacleTree.h"
#include "SensorQueue.h"
#include "MovementStack.h"

class Path {
    int cells[MaxPath];

    bool appendSegment(int goal, const ObstacleTree& obstacles) {
        int start = cells[length - 1];
        int parent[Cells + 1] = {};
        Queue q;
        q.clear();

        parent[start] = start;
        q.push(start);

        while (q.length && !parent[goal]) {
            int cell = q.pop();
            int nextCells[] = {
                cell % Width ? cell + 1 : 0,
                cell + Width,
                cell % Width == 1 ? 0 : cell - 1,
                cell - Width
            };

            for (int next : nextCells) {
                if (!validCell(next) || parent[next]) continue;
                if (obstacles.contains(next)) continue;
                parent[next] = cell;
                q.push(next);
            }
        }

        if (!parent[goal]) return false;
        int reverse[Cells], n = 0;
        for (int cell = goal; cell != start; cell = parent[cell])
            reverse[n++] = cell;
        while (n) cells[length++] = reverse[--n];
        return true;
    }

public:
    int length;

    void plan(const RouteList& route, const MovementStack& history,
              const ObstacleTree& obstacles) {
        cells[0] = history.current();
        length = 1;
        for (int i = history.target(); i < route.length; i++)
            if (!appendSegment(route.at(i), obstacles)) break;
    }

    int at(int i) const { return i >= 0 && i < length ? cells[i] : 0; }
};

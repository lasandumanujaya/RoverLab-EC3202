#include "engine.h"
#include "RouteList.h"
#include "MovementStack.h"
#include "PathFinder.h"

static RouteList route;
static ObstacleTree obstacles;
static Queue sensors;
static MovementStack history;
static Path path;
static int lastDistance;

static int step() {
    int targetIndex = history.target();
    if (targetIndex == route.length) return Complete;
    int next = path.at(1);  // The first cell in the path is our current position.
    if (!next) return NoPath;
    if (history.length == MaxPath) return Invalid;

    if (sensors.length) {
        lastDistance = sensors.pop();
        if (lastDistance <= 20) {
            if (history.contains(next)) return ProtectedCell;
            obstacles.add(next);
            return ObstacleDetected;
        }
    }

    // Save both values so Backtrack also restores the correct target.
    if (next == route.at(targetIndex)) ++targetIndex;
    history.push(next, targetIndex);
    return Moved;
}

static int execute(int op, int arg) {
    switch (op) {
    case Reset:
    case Demo:
        route.reset();
        history.reset();
        obstacles.clear();
        sensors.clear();
        lastDistance = -1;
        if (op == Demo) {
            route.append(3);
            route.append(13);
            route.append(15);
            route.append(25);
            obstacles.add(17);
            obstacles.add(7);
            obstacles.add(21);
            obstacles.add(9);
            sensors.push(75);
            sensors.push(35);
            sensors.push(12);
        }
        return Success;
    case AddWaypoint:
    case RemoveWaypoint:
        if (!validCell(arg)) return Invalid;
        if (op == RemoveWaypoint && arg == 1) return ProtectedCell;
        if (op == AddWaypoint && !route.append(arg)) return Invalid;
        if (op == RemoveWaypoint && !route.remove(arg)) return Invalid;
        history.reset();
        lastDistance = -1;
        return Success;
    case Enqueue:
        if (arg < 0 || arg > 999) return Invalid;
        return sensors.push(arg) ? Success : Invalid;
    case ToggleObstacle:
        if (!validCell(arg)) return Invalid;
        if (history.contains(arg)) return ProtectedCell;
        if (obstacles.contains(arg)) obstacles.remove(arg);
        else obstacles.add(arg);
        return Success;
    case Step:
        return step();
    case Backtrack:
        return history.pop() ? Backtracked : NoHistory;
    default:
        return Invalid;
    }
}

extern "C" int command(int op, int arg) {
    if (!route.length) execute(Reset, 0);
    int result = execute(op, arg);
    path.plan(history.current(), route.at(history.target()), obstacles);
    return result;
}

extern "C" int readState(int key, int i) {
    if (!route.length) command(Reset);
    switch (key) {
    case Current: return history.current();
    case RouteLength: return route.length;
    case RouteCell: return route.at(i);
    case QueueLength: return sensors.length;
    case Reading: return sensors.at(i);
    case HistoryLength: return history.length;
    case HistoryCell: return history.at(i);
    case IsObstacle: return obstacles.contains(i);
    case TreeSize:
    case SortedObstacle: {
        int ids[Cells];
        int count = obstacles.sorted(ids);
        if (key == TreeSize) return count;
        return i >= 0 && i < count ? ids[i] : 0;
    }
    case Target: return route.at(history.target());
    case NextCell: return path.at(1);
    case LastDistance: return lastDistance;
    case TargetIndex: return history.target();
    case PathLength: return path.length;
    case PathCell: return path.at(i);
    default: return 0;
    }
}

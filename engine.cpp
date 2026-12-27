#include "engine.h"
#include "PathFinder.h"

class Robot {
    RouteList route;
    ObstacleTree obstacles;
    Queue sensors;
    MovementStack history;
    Path path;
    int lastDistance;
    int blocked;
    int slowCell;

    void restart(bool clearQueue) {
        if (clearQueue) sensors.clear();
        history.reset();
        slowCell = 0;
        lastDistance = -1;
    }

    int readSensor(int next) {
        lastDistance = sensors.pop();
        slowCell = 0;
        if (lastDistance <= 20) {
            blocked = next;
            if (history.contains(next)) return ProtectedCell;
            obstacles.add(next);
            return ObstacleDetected;
        }
        if (lastDistance <= 50) {
            slowCell = next;
            return Caution;
        }
        return Safe;
    }

    int advance(bool sensorOnly) {
        if (sensorOnly && !sensors.length) return EmptyQueue;
        if (history.target() == route.length) return Complete;
        int next = path.at(1);
        if (!next) return NoPath;
        if (sensorOnly) return readSensor(next);
        if (history.length == MaxPath) return CapacityReached;
        if (sensors.length) {
            int result = readSensor(next);
            if (lastDistance <= 20) return result;
        }
        int goal = history.target();
        if (next == route.at(goal)) ++goal;
        history.push(next, goal);
        bool slow = next == slowCell;
        slowCell = 0;
        return slow ? MovedSlowly : Moved;
    }

public:
    int execute(int op, int arg) {
        blocked = 0;
        switch (op) {
        case Reset:
        case Demo:
            route.reset();
            obstacles.clear();
            restart(true);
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
        case RemoveWaypoint: {
            if (!validCell(arg)) return InvalidValue;
            int status = op == AddWaypoint ? route.append(arg) : route.remove(arg);
            if (status == Success) restart(false);
            return status;
        }
        case Enqueue:
            if (arg < 0 || arg > 999) return InvalidValue;
            return sensors.push(arg) ? Success : CapacityReached;
        case ProcessSensor:
        case Step:
            return advance(op == ProcessSensor);
        case ToggleObstacle:
            if (!validCell(arg)) return InvalidValue;
            if (history.contains(arg)) return ProtectedCell;
            if (obstacles.contains(arg)) obstacles.remove(arg);
            else {
                obstacles.add(arg);
                blocked = arg;
            }
            slowCell = 0;
            return Success;
        case Backtrack:
            if (!history.pop()) return NoHistory;
            slowCell = 0;
            return Backtracked;
        case Restart:
            restart(true);
            return Success;
        default:
            return InvalidValue;
        }
    }

    void plan() { path.plan(route, history, obstacles); }

    int read(int key, int i) const {
        switch (key) {
        case Current: return history.current();
        case RouteLength: return route.length;
        case RouteCell: return route.at(i);
        case QueueLength: return sensors.length;
        case Reading: return sensors.at(i);
        case HistoryLength: return history.length;
        case HistoryCell: return history.at(i);
        case IsObstacle: return obstacles.contains(i);
        case TreeRoot: return obstacles.rootId();
        case LeftChild: return obstacles.child(i, false);
        case RightChild: return obstacles.child(i, true);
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
        case BlockedCell: return blocked;
        case TargetIndex: return history.target();
        case PathLength: return path.length;
        case PathCell: return path.at(i);
        default: return 0;
        }
    }
};

static Robot robot;
static bool initialized;

extern "C" int command(int op, int arg) {
    if (!initialized) {
        robot.execute(Reset, 0);
        robot.plan();
        initialized = true;
    }
    int result = robot.execute(op, arg);
    robot.plan();
    return result;
}

extern "C" int readState(int key, int index) {
    if (!initialized) command(Reset);
    return robot.read(key, index);
}

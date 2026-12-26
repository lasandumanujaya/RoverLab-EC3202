#include "engine.h"

constexpr int Width = 5;
constexpr int Cells = Width * Width;
constexpr int MaxPath = Cells * Cells;
constexpr int QueueCapacity = 32;

bool validCell(int id) {
    return id >= 1 && id <= Cells;
}

class RouteList {
    class Waypoint {
    public:
        int id;
        Waypoint* next;
    };

    Waypoint nodes[Cells + 1];
    Waypoint* head;

public:
    int length;

    void reset() {
        head = &nodes[1];
        head->id = 1;
        head->next = nullptr;
        length = 1;
    }

    int at(int index) const {
        if (index < 0 || index >= length) return 0;
        Waypoint* node = head;
        while (index-- > 0) node = node->next;
        return node->id;
    }

    int append(int id) {
        Waypoint* tail = head;
        while (true) {
            if (tail->id == id) return DuplicateWaypoint;
            if (tail->next == nullptr) break;
            tail = tail->next;
        }
        Waypoint* node = &nodes[id];
        node->id = id;
        node->next = nullptr;
        tail->next = node;
        ++length;
        return Success;
    }

    int remove(int id) {
        if (id == 1) return ProtectedCell;
        Waypoint* prev = head;
        while (prev->next && prev->next->id != id) prev = prev->next;
        if (!prev->next) return MissingWaypoint;
        prev->next = prev->next->next;
        --length;
        return Success;
    }
};

class ObstacleTree {
    class Node {
    public:
        int id;
        Node* left;
        Node* right;
    };

    Node nodes[Cells + 1];
    Node* root;

    Node* find(int id) const {
        Node* node = root;
        while (node && node->id != id) {
            node = id < node->id ? node->left : node->right;
        }
        return node;
    }

    Node* insert(Node* node, int id) {
        if (!node) {
            Node* added = &nodes[id];
            added->id = id;
            added->left = added->right = nullptr;
            return added;
        }
        if (id < node->id) node->left = insert(node->left, id);
        else if (id > node->id) node->right = insert(node->right, id);
        return node;
    }

    Node* erase(Node* node, int id) {
        if (!node) return nullptr;
        if (id < node->id) node->left = erase(node->left, id);
        else if (id > node->id) node->right = erase(node->right, id);
        else {
            if (!node->left) return node->right;
            if (!node->right) return node->left;
            Node* successor = node->right;
            while (successor->left) successor = successor->left;
            successor->right = erase(node->right, successor->id);
            successor->left = node->left;
            return successor;
        }
        return node;
    }

    void inorder(Node* node, int ids[], int& count) const {
        if (!node) return;
        inorder(node->left, ids, count);
        ids[count++] = node->id;
        inorder(node->right, ids, count);
    }

public:
    void clear() { root = nullptr; }
    bool contains(int id) const { return find(id) != nullptr; }
    void add(int id) { root = insert(root, id); }
    void remove(int id) { root = erase(root, id); }
    int rootId() const { return root ? root->id : 0; }

    int child(int id, bool right) const {
        Node* node = find(id);
        if (!node) return 0;
        Node* next = right ? node->right : node->left;
        return next ? next->id : 0;
    }

    int sorted(int index, bool countOnly) const {
        int ids[Cells];
        int count = 0;
        inorder(root, ids, count);
        if (countOnly) return count;
        return index >= 0 && index < count ? ids[index] : 0;
    }
};

class Queue {
    int data[QueueCapacity];
    int front;
public:
    int length;

    void clear() { front = length = 0; }

    bool push(int value) {
        if (length == QueueCapacity) return false;
        data[(front + length) % QueueCapacity] = value;
        ++length;
        return true;
    }

    int at(int index) const {
        if (index < 0 || index >= length) return 0;
        return data[(front + index) % QueueCapacity];
    }

    int pop() {
        if (!length) return -1;
        int value = data[front];
        front = (front + 1) % QueueCapacity;
        --length;
        return value;
    }
};

class MovementStack {
    class Position {
    public:
        int cell;
        int targetIndex;
    };
    Position entries[MaxPath];

public:
    int length;

    void reset() {
        length = 0;
        push(1, 1);
    }

    void push(int cell, int target) {
        entries[length].cell = cell;
        entries[length].targetIndex = target;
        ++length;
    }

    bool pop() {
        if (length == 1) return false;
        --length;
        return true;
    }

    int at(int i) const {
        return i >= 0 && i < length ? entries[i].cell : 0;
    }

    int current() const { return entries[length - 1].cell; }
    int target() const { return entries[length - 1].targetIndex; }

    bool contains(int id) const {
        for (int i = 0; i < length; ++i)
            if (entries[i].cell == id) return true;
        return false;
    }
};

class Path {
    int cells[MaxPath];

    bool appendSegment(int goal, const ObstacleTree& obstacles) {
        int start = cells[length - 1];
        if (obstacles.contains(goal)) return false;

        int parent[Cells + 1];
        for (int i = 1; i <= Cells; ++i) parent[i] = 0;
        parent[start] = start;
        Queue frontier;
        frontier.clear();
        frontier.push(start);

        while (frontier.length && !parent[goal]) {
            int cell = frontier.pop();
            int right = cell % Width == 0 ? 0 : cell + 1;
            int left = cell % Width == 1 ? 0 : cell - 1;
            int neighbors[] = {right, cell + Width, left, cell - Width};
            for (int next : neighbors) {
                if (!validCell(next) || parent[next] || obstacles.contains(next)) continue;
                parent[next] = cell;
                frontier.push(next);
            }
        }

        if (!parent[goal]) return false;
        int reversed[Cells];
        int count = 0;
        for (int cell = goal; cell != start; cell = parent[cell])
            reversed[count++] = cell;
        while (count) cells[length++] = reversed[--count];
        return true;
    }

public:
    int length;

    void plan(const RouteList& route, const MovementStack& history, const ObstacleTree& obstacles) {
        cells[0] = history.current();
        length = 1;
        for (int i = history.target(); i < route.length; ++i) {
            if (!appendSegment(route.at(i), obstacles)) break;
        }
    }

    int at(int i) const { return i >= 0 && i < length ? cells[i] : 0; }
};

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
            if (result != Safe && result != Caution) return result;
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
        case TreeSize: return obstacles.sorted(0, true);
        case SortedObstacle: return obstacles.sorted(i, false);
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

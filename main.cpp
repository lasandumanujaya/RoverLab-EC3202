#include "engine.h"
#include "Grid.h"
#include <iomanip>
#include <iostream>
using namespace std;

void showList(const char* title, int countKey, int itemKey) {
    cout << title;
    int count = readState(countKey);
    if (!count) cout << "empty";
    for (int i = 0; i < count; ++i) {
        if (i) cout << " -> ";
        cout << readState(itemKey, i);
    }
    cout << '\n';
}

void showState() {
    cout << "\nRobot R    Obstacle X    Target T\n";
    for (int id = 1; id <= Cells; ++id) {
        char mark = ' ';
        if (id == readState(Current)) mark = 'R';
        else if (readState(IsObstacle, id)) mark = 'X';
        else if (id == readState(Target)) mark = 'T';
        cout << setw(2) << id << mark << (id % Width == 0 ? '\n' : ' ');
    }

    showList("Route          ", RouteLength, RouteCell);
    showList("Sensor queue   ", QueueLength, Reading);
    showList("Stack to top   ", HistoryLength, HistoryCell);
    showList("BST inorder    ", TreeSize, SortedObstacle);
    showList("Path to target ", PathLength, PathCell);
}

int main() {
    const char* messages[] = {
        "Updated.", "Moved.", "Obstacle detected. Stopped.", "No pending waypoints.",
        "No path to target.", "Invalid action or value.", "Cell protected by history.",
        "Already at the start.", "Backtracked."
    };
    cout << "RoverLab | A reading of 20 cm or less stops the robot.\n";
    while (true) {
        showState();
        cout << "\n1 Add waypoint    2 Remove waypoint    3 Queue sensor\n"
             << "4 Toggle obstacle 5 Step               6 Backtrack\n"
             << "7 Load demo       8 Run                9 Exit       0 Clear all\n"
             << "Choice > ";

        int op, value = 0;
        if (!(cin >> op) || op == 9) break;
        if (op == AddWaypoint || op == RemoveWaypoint || op == ToggleObstacle || op == Enqueue) {
            cout << (op == Enqueue ? "Distance (0-999 cm) > " : "Cell (1-25) > ");
            if (!(cin >> value)) break;
        }

        int result;
        do {
            result = command(op == 8 ? Step : op, value);
            cout << messages[result] << " Position " << readState(Current) << '\n';
        } while (op == 8 && result == Moved);
    }
}

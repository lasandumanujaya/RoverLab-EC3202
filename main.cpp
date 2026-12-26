#include "engine.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

bool readNumber(const string& prompt, int& number) {
    string line;
    while (cout << prompt && getline(cin, line)) {
        istringstream input(line);
        char extra;
        if ((input >> number) && !(input >> extra)) return true;
        cout << "Enter one integer.\n";
    }
    return false;
}

void showList(const string& title, int countKey, int itemKey) {
    cout << title;
    int count = readState(countKey);
    if (count == 0) cout << "empty";
    for (int i = 0; i < count; ++i) {
        if (i > 0) cout << " -> ";
        cout << readState(itemKey, i);
    }
    cout << '\n';
}

void showState() {
    cout << "\nRobot R    Obstacle X    Target T\n";
    for (int id = 1; id <= 25; ++id) {
        char mark = ' ';
        if (id == readState(Current)) mark = 'R';
        else if (readState(IsObstacle, id)) mark = 'X';
        else if (id == readState(Target)) mark = 'T';
        cout << setw(2) << id << mark << (id % 5 == 0 ? '\n' : ' ');
    }

    showList("Route          ", RouteLength, RouteCell);
    showList("Sensor queue   ", QueueLength, Reading);
    showList("Stack to top   ", HistoryLength, HistoryCell);
    showList("BST inorder    ", TreeSize, SortedObstacle);
    showList("Planned path   ", PathLength, PathCell);
    cout << "Position " << readState(Current);
    if (readState(Target)) cout << "    Target " << readState(Target);
    cout << "\n\n";
}

int perform(int op, int value = 0) {
    const char* messages[] = {
        "Updated.", "Moved.", "Moved slowly.", "Obstacle detected. Robot stopped.",
        "Clear ahead.", "Caution. Slow down.", "No pending waypoints.",
        "No path to the next waypoint.", "The sensor queue is empty.",
        "Already at the start.", "That waypoint already exists.", "Invalid value.",
        "Capacity reached.", "This cell is protected.", "Waypoint not found.",
        "Backtracked."
    };
    int result = command(op, value);
    cout << messages[result] << " Position " << readState(Current);
    if (readState(BlockedCell)) cout << "    Blocked cell " << readState(BlockedCell);
    cout << '\n';
    return result;
}

int main() {
    cout << "Robot Navigation\n";
    while (true) {
        showState();
        cout << " 1 Add waypoint      2 Delete waypoint     3 Queue sensor\n"
             << " 4 Process sensor    5 Toggle obstacle     6 Step\n"
             << " 7 Backtrack         8 Restart route       9 Load demo\n"
             << "10 Auto navigate    11 Exit                0 Clear all\n";

        int op, value = 0;
        if (!readNumber("Choice > ", op) || op == 11) break;
        if (op == AddWaypoint || op == RemoveWaypoint || op == ToggleObstacle) {
            if (!readNumber("Cell ID (1-25) > ", value)) break;
        } else if (op == Enqueue) {
            if (!readNumber("Distance in cm (0-999) > ", value)) break;
        }

        if (op == 10) {
            int result;
            do {
                result = perform(Step);
            } while (result == Moved || result == MovedSlowly);
        } else {
            perform(op, value);
        }
    }
}

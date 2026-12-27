#include "Navigation.h"
using namespace std;

int main() {
    RouteList route;
    ObstacleTree tree;
    queue<int> sensors;
    stack<Position> history;
    route.add(1);
    history.push({1, 1});

    int choice, value = 0;
    while (true) {
        cout << "\n1 Add waypoint   2 Add obstacle   3 Add sensor\n"
             << "4 Move (BFS)     5 Backtrack      6 Show state\n"
             << "7 Exit\nChoice: ";
        if (!(cin >> choice) || choice == 7) break;

        if (choice >= 1 && choice <= 3) {
            cout << "Value: ";
            if (!(cin >> value)) break;
        }

        if (choice == 1 && validCell(value)) {
            if (route.add(value)) {
                history = {};
                history.push({1, 1});
                cout << "Waypoint added. Route restarted.\n";
            }
        } else if (choice == 2 && validCell(value)) {
            if (value != 1 && value != history.top().cell) {
                tree.add(value);
                cout << "Obstacle added.\n";
            }
        } else if (choice == 3 && value >= 0) {
            sensors.push(value);
        } else if (choice == 4) {
            move(route, tree, sensors, history);
        } else if (choice == 5) {
            if (history.size() > 1) {
                history.pop();
                cout << "Backtracked to " << history.top().cell << "\n";
            } else cout << "Already at start.\n";
        } else if (choice == 6) {
            cout << "Route: ";
            route.show();
            cout << "Obstacles: ";
            tree.show();
            cout << "Queued sensors: " << sensors.size()
                 << "\nPosition: " << history.top().cell
                 << "\nMovement history: " << history.size() << "\n";
        } else cout << "Invalid choice or value.\n";
    }
}

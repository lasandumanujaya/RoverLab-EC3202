#pragma once
#include <iostream>

class Waypoint {
public:
    int id;
    Waypoint* next;
    Waypoint(int value) : id(value), next(nullptr) {}
};

class RouteList {
    Waypoint* head = nullptr;

public:
    ~RouteList() {
        while (head) {
            Waypoint* node = head;
            head = head->next;
            delete node;
        }
    }

    bool add(int id) {
        Waypoint* last = nullptr;
        for (Waypoint* p = head; p; p = p->next) {
            if (p->id == id) return false;
            last = p;
        }
        Waypoint* node = new Waypoint(id);
        if (last) last->next = node;
        else head = node;
        return true;
    }

    int at(int index) const {
        Waypoint* p = head;
        while (p && index--) p = p->next;
        return p ? p->id : 0;
    }

    void show() const {
        for (Waypoint* p = head; p; p = p->next)
            std::cout << p->id << " -> ";
        std::cout << "END\n";
    }
};

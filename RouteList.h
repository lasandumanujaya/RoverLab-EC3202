#pragma once
#include "Grid.h"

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
        *head = {1, nullptr};
        length = 1;
    }

    int at(int index) const {
        if (index < 0 || index >= length) return 0;
        Waypoint* p = head;
        for (int i = 0; i < index; i++) p = p->next;
        return p->id;
    }

    bool append(int id) {
        Waypoint* p = head;
        while (p->next) {
            if (p->id == id) return false;
            p = p->next;
        }
        if (p->id == id) return false;

        nodes[id] = {id, nullptr};
        p->next = &nodes[id];
        length++;
        return true;
    }

    bool remove(int id) {
        Waypoint* p = head;
        while (p->next && p->next->id != id) p = p->next;
        if (!p->next) return false;
        p->next = p->next->next;
        length--;
        return true;
    }
};

#pragma once
#include "Grid.h"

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

    void push(int cell, int targetIndex) {
        entries[length++] = {cell, targetIndex};
    }

    bool pop() {
        if (length == 1) return false;
        length--;
        return true;
    }

    int at(int i) const {
        return i >= 0 && i < length ? entries[i].cell : 0;
    }

    int current() const { return entries[length - 1].cell; }
    int target() const { return entries[length - 1].targetIndex; }

    bool contains(int id) const {
        for (int i = 0; i < length; i++)
            if (entries[i].cell == id) return true;
        return false;
    }
};

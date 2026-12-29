#pragma once
#include "Grid.h"

class Queue {
    int data[QueueCapacity];
    int front = 0;

public:
    int length = 0;

    void clear() { front = length = 0; }

    bool push(int value) {
        if (length == QueueCapacity) return false;
        data[(front + length) % QueueCapacity] = value;
        length++;
        return true;
    }

    int at(int i) const {
        if (i < 0 || i >= length) return 0;
        return data[(front + i) % QueueCapacity];
    }

    int pop() {
        if (length == 0) return -1;
        int value = data[front];
        front = (front + 1) % QueueCapacity;
        length--;
        return value;
    }
};

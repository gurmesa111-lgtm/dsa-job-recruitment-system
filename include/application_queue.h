#pragma once

#include "models.h"

class CircularIntakeQueue {
private:
    static const int MAX_QUEUE = 100;

    Application items[MAX_QUEUE];

    int front;
    int rear;
    int queueSize;

public:
    CircularIntakeQueue();

    bool isEmpty() const;
    bool isFull() const;

    bool enqueue(const Application& app);
    bool dequeue(Application& outApp);
    bool peek(Application& outApp) const;

    int getSize() const;

    void display() const;
};

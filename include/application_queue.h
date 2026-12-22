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

struct DequeNode {
    Application data;
    DequeNode* prev;
    DequeNode* next;
};

class UrgentReviewDeque {
private:
    DequeNode* frontPtr;
    DequeNode* rearPtr;
    int dequeSize;

public:
    UrgentReviewDeque();
    ~UrgentReviewDeque();

    UrgentReviewDeque(const UrgentReviewDeque&) = delete;
    UrgentReviewDeque& operator=(const UrgentReviewDeque&) = delete;

    bool isEmpty() const;
    int getSize() const;

    bool enqueueFront(const Application& app);
    bool enqueueRear(const Application& app);
    bool dequeueFront(Application& outApp);
    bool dequeueRear(Application& outApp);

    bool peekFront(Application& outApp) const;
    bool peekRear(Application& outApp) const;

    void display() const;
};

struct WaitingNode {
    Application data;
    WaitingNode* next;
};

class InterviewWaitingQueue {
private:
    WaitingNode* head_ptr;
    WaitingNode* tail_ptr;
    int waitingSize;

public:
    InterviewWaitingQueue();
    ~InterviewWaitingQueue();

    InterviewWaitingQueue(const InterviewWaitingQueue&) = delete;
    InterviewWaitingQueue& operator=(const InterviewWaitingQueue&) = delete;

    bool isEmpty() const;
    int getSize() const;

    bool enqueue(const Application& app);
    bool dequeue(Application& outApp);
    bool peek(Application& outApp) const;

    void display() const;
};

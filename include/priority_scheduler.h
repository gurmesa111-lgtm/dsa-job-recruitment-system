#pragma once

#include "models.h"

struct PriorityNode {
    Application data;
    PriorityNode* next;
};

class InterviewPriorityQueue {
private:
    PriorityNode* head;
    PriorityNode* tail;
    int queueSize;

    // Returns true if 'a' strictly outranks 'b'.
    // Lower priorityTier wins; ties break by higher matchScore;
    // equal tier and score return false so existing FIFO order is preserved.
    static bool hasHigherPriority(const Application& a, const Application& b);

    void appendTail(const Application& app);

public:
    InterviewPriorityQueue();
    ~InterviewPriorityQueue();

    InterviewPriorityQueue(const InterviewPriorityQueue&) = delete;
    InterviewPriorityQueue& operator=(const InterviewPriorityQueue&) = delete;

    bool isEmpty() const;
    int getSize() const;

    bool enqueue(const Application& app);
    bool dequeueHighestPriority(Application& outApp);
    bool peek(Application& outApp) const;

    void demergeByTier(InterviewPriorityQueue& urgentQ, InterviewPriorityQueue& standardQ);
    void mergeQueues(InterviewPriorityQueue& highQ, InterviewPriorityQueue& lowQ);

    void display() const;
};

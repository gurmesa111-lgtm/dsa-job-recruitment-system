#include <iostream>
#include "priority_scheduler.h"

using namespace std;

InterviewPriorityQueue::InterviewPriorityQueue()
    : head(nullptr), tail(nullptr), queueSize(0) {}

InterviewPriorityQueue::~InterviewPriorityQueue() {
    PriorityNode* current = head;
    while (current != nullptr) {
        PriorityNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    queueSize = 0;
}

bool InterviewPriorityQueue::hasHigherPriority(const Application& a, const Application& b) {
    if (a.priorityTier != b.priorityTier) {
        return a.priorityTier < b.priorityTier;
    }
    return a.matchScore > b.matchScore;
}

void InterviewPriorityQueue::appendTail(const Application& app) {
    PriorityNode* newNode = new PriorityNode{app, nullptr};

    if (tail == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }

    queueSize++;
}

bool InterviewPriorityQueue::isEmpty() const {
    return queueSize == 0;
}

int InterviewPriorityQueue::getSize() const {
    return queueSize;
}

bool InterviewPriorityQueue::enqueue(const Application& app) {
    PriorityNode* newNode = new PriorityNode{app, nullptr};

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        queueSize++;
        return true;
    }

    if (hasHigherPriority(app, head->data)) {
        newNode->next = head;
        head = newNode;
        queueSize++;
        return true;
    }

    PriorityNode* current = head;
    while (current->next != nullptr && !hasHigherPriority(app, current->next->data)) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
    if (newNode->next == nullptr) {
        tail = newNode;
    }

    queueSize++;
    return true;
}

bool InterviewPriorityQueue::dequeueHighestPriority(Application& outApp) {
    if (head == nullptr) {
        return false;
    }

    PriorityNode* target = head;
    outApp = target->data;
    head = head->next;

    if (head == nullptr) {
        tail = nullptr;
    }

    delete target;
    queueSize--;
    return true;
}

bool InterviewPriorityQueue::peek(Application& outApp) const {
    if (head == nullptr) {
        return false;
    }

    outApp = head->data;
    return true;
}

void InterviewPriorityQueue::demergeByTier(InterviewPriorityQueue& urgentQ,
                                           InterviewPriorityQueue& standardQ) {
    if (this == &urgentQ || this == &standardQ || &urgentQ == &standardQ) {
        return;
    }

    Application currentApp{};
    while (dequeueHighestPriority(currentApp)) {
        if (currentApp.priorityTier == 1) {
            urgentQ.enqueue(currentApp);
        } else {
            standardQ.enqueue(currentApp);
        }
    }
}

void InterviewPriorityQueue::mergeQueues(InterviewPriorityQueue& highQ,
                                         InterviewPriorityQueue& lowQ) {
    if (this == &highQ || this == &lowQ) {
        return;
    }

    // Append in queue order so all highQ entries stay ahead of lowQ entries
    // while keeping each source queue's internal priority order intact.
    Application currentApp{};
    while (highQ.dequeueHighestPriority(currentApp)) {
        appendTail(currentApp);
    }

    if (&lowQ != &highQ) {
        while (lowQ.dequeueHighestPriority(currentApp)) {
            appendTail(currentApp);
        }
    }
}

void InterviewPriorityQueue::display() const {
    if (isEmpty()) {
        cout << "Interview priority queue is empty!" << endl;
        return;
    }

    cout << "\n--- Interview Priority Queue ---\n";
    PriorityNode* current = head;
    while (current != nullptr) {
        cout << "Application ID: " << current->data.applicationID
             << " | Tier: " << current->data.priorityTier
             << " | Score: " << current->data.matchScore
             << " | Applicant ID: " << current->data.applicantID
             << " | Vacancy ID: " << current->data.vacancyID << endl;
        current = current->next;
    }
}

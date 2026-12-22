#include <iostream>
#include "application_queue.h"

using namespace std;

// Constructor
CircularIntakeQueue::CircularIntakeQueue() {
    front = -1;
    rear = -1;
    queueSize = 0;
}

// Check whether queue is empty
bool CircularIntakeQueue::isEmpty() const {
    return queueSize == 0;
}

// Check whether queue is full
bool CircularIntakeQueue::isFull() const {
    return queueSize == MAX_QUEUE;
}

// Insert application
bool CircularIntakeQueue::enqueue(const Application& app) {

    if (isFull()) {
        cout << "Queue is full!" << endl;
        return false;
    }

    rear = (rear + 1) % MAX_QUEUE;

    if (front == -1) {
        front = 0;
    }

    items[rear] = app;

    queueSize++;

    return true;
}

// Remove application
bool CircularIntakeQueue::dequeue(Application& outApp) {

    if (isEmpty()) {
        cout << "Queue is empty!" << endl;
        return false;
    }

    outApp = items[front];

    front = (front + 1) % MAX_QUEUE;

    queueSize--;

    if (queueSize == 0) {
        front = -1;
        rear = -1;
    }

    return true;
}

// View first application without removing it
bool CircularIntakeQueue::peek(Application& outApp) const {

    if (isEmpty()) {
        return false;
    }

    outApp = items[front];

    return true;
}

// Return number of applications
int CircularIntakeQueue::getSize() const {
    return queueSize;
}

// Display all applications
void CircularIntakeQueue::display() const {

    if (isEmpty()) {
        cout << "Queue is empty!" << endl;
        return;
    }

    cout << "\n--- Application Intake Queue ---\n";

    for (int i = 0; i < queueSize; i++) {

        int index = (front + i) % MAX_QUEUE;

        cout << "Application ID: "
             << items[index].applicationID << endl;

        cout << "Applicant ID: "
             << items[index].applicantID << endl;

        cout << "Vacancy ID: "
             << items[index].vacancyID << endl;

        cout << "------------------------\n";
    }
}

// ==================== UrgentReviewDeque ====================

UrgentReviewDeque::UrgentReviewDeque()
    : frontPtr(nullptr), rearPtr(nullptr), dequeSize(0) {}

UrgentReviewDeque::~UrgentReviewDeque() {
    DequeNode* current = frontPtr;
    while (current != nullptr) {
        DequeNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    frontPtr = nullptr;
    rearPtr = nullptr;
    dequeSize = 0;
}

bool UrgentReviewDeque::isEmpty() const {
    return dequeSize == 0;
}

int UrgentReviewDeque::getSize() const {
    return dequeSize;
}

bool UrgentReviewDeque::enqueueFront(const Application& app) {
    DequeNode* newNode = new DequeNode{app, nullptr, frontPtr};

    if (frontPtr == nullptr) {
        frontPtr = newNode;
        rearPtr = newNode;
    } else {
        frontPtr->prev = newNode;
        frontPtr = newNode;
    }

    dequeSize++;
    return true;
}

bool UrgentReviewDeque::enqueueRear(const Application& app) {
    DequeNode* newNode = new DequeNode{app, rearPtr, nullptr};

    if (rearPtr == nullptr) {
        frontPtr = newNode;
        rearPtr = newNode;
    } else {
        rearPtr->next = newNode;
        rearPtr = newNode;
    }

    dequeSize++;
    return true;
}

bool UrgentReviewDeque::dequeueFront(Application& outApp) {
    if (frontPtr == nullptr) {
        return false;
    }

    DequeNode* target = frontPtr;
    outApp = target->data;

    if (frontPtr == rearPtr) {
        frontPtr = nullptr;
        rearPtr = nullptr;
    } else {
        frontPtr = frontPtr->next;
        frontPtr->prev = nullptr;
    }

    delete target;
    dequeSize--;
    return true;
}

bool UrgentReviewDeque::dequeueRear(Application& outApp) {
    if (rearPtr == nullptr) {
        return false;
    }

    DequeNode* target = rearPtr;
    outApp = target->data;

    if (frontPtr == rearPtr) {
        frontPtr = nullptr;
        rearPtr = nullptr;
    } else {
        rearPtr = rearPtr->prev;
        rearPtr->next = nullptr;
    }

    delete target;
    dequeSize--;
    return true;
}

bool UrgentReviewDeque::peekFront(Application& outApp) const {
    if (frontPtr == nullptr) {
        return false;
    }

    outApp = frontPtr->data;
    return true;
}

bool UrgentReviewDeque::peekRear(Application& outApp) const {
    if (rearPtr == nullptr) {
        return false;
    }

    outApp = rearPtr->data;
    return true;
}

void UrgentReviewDeque::display() const {
    if (isEmpty()) {
        cout << "Urgent review deque is empty!" << endl;
        return;
    }

    cout << "\n--- Urgent Review Deque ---\n";
    DequeNode* current = frontPtr;
    while (current != nullptr) {
        cout << "Application ID: " << current->data.applicationID
             << " | Applicant ID: " << current->data.applicantID
             << " | Vacancy ID: " << current->data.vacancyID
             << " | Tier: " << current->data.priorityTier
             << " | Score: " << current->data.matchScore << endl;
        current = current->next;
    }
}

// ==================== InterviewWaitingQueue ====================

InterviewWaitingQueue::InterviewWaitingQueue()
    : head_ptr(nullptr), tail_ptr(nullptr), waitingSize(0) {}

InterviewWaitingQueue::~InterviewWaitingQueue() {
    WaitingNode* current = head_ptr;
    while (current != nullptr) {
        WaitingNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head_ptr = nullptr;
    tail_ptr = nullptr;
    waitingSize = 0;
}

bool InterviewWaitingQueue::isEmpty() const {
    return waitingSize == 0;
}

int InterviewWaitingQueue::getSize() const {
    return waitingSize;
}

bool InterviewWaitingQueue::enqueue(const Application& app) {
    WaitingNode* newNode = new WaitingNode{app, nullptr};

    if (tail_ptr == nullptr) {
        head_ptr = newNode;
        tail_ptr = newNode;
    } else {
        tail_ptr->next = newNode;
        tail_ptr = newNode;
    }

    waitingSize++;
    return true;
}

bool InterviewWaitingQueue::dequeue(Application& outApp) {
    if (head_ptr == nullptr) {
        return false;
    }

    WaitingNode* target = head_ptr;
    outApp = target->data;
    head_ptr = head_ptr->next;

    if (head_ptr == nullptr) {
        tail_ptr = nullptr;
    }

    delete target;
    waitingSize--;
    return true;
}

bool InterviewWaitingQueue::peek(Application& outApp) const {
    if (head_ptr == nullptr) {
        return false;
    }

    outApp = head_ptr->data;
    return true;
}

void InterviewWaitingQueue::display() const {
    if (isEmpty()) {
        cout << "Interview waiting queue is empty!" << endl;
        return;
    }

    cout << "\n--- Interview Waiting Queue ---\n";
    WaitingNode* current = head_ptr;
    while (current != nullptr) {
        cout << "Application ID: " << current->data.applicationID
             << " | Applicant ID: " << current->data.applicantID
             << " | Vacancy ID: " << current->data.vacancyID << endl;
        current = current->next;
    }
}

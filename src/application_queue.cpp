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

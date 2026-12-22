#include <iostream>
#include "circular_recruiter.h"

using namespace std;

CircularRecruiterRing::CircularRecruiterRing()
    : tail(nullptr), cursor(nullptr), ringSize(0) {}

CircularRecruiterRing::~CircularRecruiterRing() {
    if (tail == nullptr) {
        return;
    }

    RecruiterNode* head = tail->next;
    tail->next = nullptr; // Break the circle for linear cleanup.

    RecruiterNode* current = head;
    while (current != nullptr) {
        RecruiterNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    tail = nullptr;
    cursor = nullptr;
    ringSize = 0;
}

RecruiterNode* CircularRecruiterRing::findNode(int recruiterID) const {
    if (tail == nullptr) {
        return nullptr;
    }

    RecruiterNode* head = tail->next;
    RecruiterNode* current = head;
    do {
        if (current->data.recruiterID == recruiterID) {
            return current;
        }
        current = current->next;
    } while (current != head);

    return nullptr;
}

bool CircularRecruiterRing::isEmpty() const {
    return ringSize == 0;
}

int CircularRecruiterRing::getSize() const {
    return ringSize;
}

bool CircularRecruiterRing::insertEnd(const Recruiter& r) {
    if (findNode(r.recruiterID) != nullptr) {
        return false; // Reject duplicate recruiter IDs.
    }

    RecruiterNode* newNode = new RecruiterNode{r, nullptr, nullptr};

    if (tail == nullptr) {
        newNode->next = newNode;
        newNode->prev = newNode;
        tail = newNode;
        cursor = newNode;
    } else {
        RecruiterNode* head = tail->next;
        newNode->next = head;
        newNode->prev = tail;
        tail->next = newNode;
        head->prev = newNode;
        tail = newNode;
    }

    ringSize++;
    return true;
}

bool CircularRecruiterRing::deleteRecruiter(int recruiterID) {
    RecruiterNode* target = findNode(recruiterID);
    if (target == nullptr) {
        return false;
    }

    if (target->next == target) {
        // Only node in the ring.
        tail = nullptr;
        cursor = nullptr;
    } else {
        if (cursor == target) {
            cursor = target->next;
        }

        target->prev->next = target->next;
        target->next->prev = target->prev;

        if (target == tail) {
            tail = target->prev;
        }
    }

    delete target;
    ringSize--;
    return true;
}

Recruiter* CircularRecruiterRing::assignNextRecruiter() {
    if (tail == nullptr) {
        return nullptr;
    }

    if (cursor == nullptr) {
        cursor = tail->next;
    }

    RecruiterNode* assigned = cursor;
    assigned->data.assignedCount++;
    cursor = cursor->next;
    return &assigned->data;
}

void CircularRecruiterRing::displayForward() const {
    if (tail == nullptr) {
        cout << "Recruiter ring is empty!" << endl;
        return;
    }

    cout << "\n--- Recruiter Ring (Forward) ---\n";
    RecruiterNode* head = tail->next;
    RecruiterNode* current = head;
    do {
        cout << "Recruiter ID: " << current->data.recruiterID
             << " | Name: " << current->data.name
             << " | Dept: " << current->data.specialtyDept
             << " | Assigned: " << current->data.assignedCount << endl;
        current = current->next;
    } while (current != head);
}

void CircularRecruiterRing::displayBackward() const {
    if (tail == nullptr) {
        cout << "Recruiter ring is empty!" << endl;
        return;
    }

    cout << "\n--- Recruiter Ring (Backward) ---\n";
    RecruiterNode* current = tail;
    do {
        cout << "Recruiter ID: " << current->data.recruiterID
             << " | Name: " << current->data.name
             << " | Dept: " << current->data.specialtyDept
             << " | Assigned: " << current->data.assignedCount << endl;
        current = current->prev;
    } while (current != tail);
}

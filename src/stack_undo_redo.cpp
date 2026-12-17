#include "stack_undo_redo.h"

// --- CharStack ---
CharStack::CharStack() {
    top = -1;
}

bool CharStack::isEmpty() const {
    return top == -1;
}

bool CharStack::isFull() const {
    return top == MAX_STACK - 1;
}

bool CharStack::push(char c) {
    if (isFull()) return false; // Overflow guard
    items[++top] = c;
    return true;
}

bool CharStack::pop(char& out) {
    if (isEmpty()) return false; // Underflow guard
    out = items[top--];
    return true;
}

bool CharStack::peek(char& out) const {
    if (isEmpty()) return false;
    out = items[top];
    return true;
}

// --- DoubleStack ---
DoubleStack::DoubleStack() {
    top = -1;
}

bool DoubleStack::isEmpty() const {
    return top == -1;
}

bool DoubleStack::isFull() const {
    return top == MAX_STACK - 1;
}

bool DoubleStack::push(double val) {
    if (isFull()) return false;
    items[++top] = val;
    return true;
}

bool DoubleStack::pop(double& out) {
    if (isEmpty()) return false;
    out = items[top--];
    return true;
}

// --- StatusActionStack (Linked Stack) ---
StatusActionStack::StatusActionStack() {
    topPtr = nullptr;
    size = 0;
}

StatusActionStack::~StatusActionStack() {
    makeEmpty();
}

void StatusActionStack::push(const StatusChangeRecord& rec) {
    StackNode* node = new StackNode;
    node->data = rec;
    node->next = topPtr;
    topPtr = node;
    size++;
}

bool StatusActionStack::pop(StatusChangeRecord& outRec) {
    if (isEmpty()) return false;
    StackNode* temp = topPtr;
    outRec = temp->data;
    topPtr = topPtr->next;
    delete temp;
    size--;
    return true;
}

bool StatusActionStack::peek(StatusChangeRecord& outRec) const {
    if (isEmpty()) return false;
    outRec = topPtr->data;
    return true;
}

bool StatusActionStack::isEmpty() const {
    return topPtr == nullptr;
}

int StatusActionStack::getSize() const {
    return size;
}

void StatusActionStack::makeEmpty() {
    while (topPtr != nullptr) {
        StackNode* temp = topPtr;
        topPtr = topPtr->next;
        delete temp;
    }
    size = 0;
}

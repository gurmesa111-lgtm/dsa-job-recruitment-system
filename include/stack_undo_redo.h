#pragma once
#include "models.h"

const int MAX_STACK = 100;

// Chapter 4: Array-Based Char Stack (used for brackets & infix-to-postfix)
class CharStack {
private:
    char items[MAX_STACK];
    int top;

public:
    CharStack();
    bool isEmpty() const;
    bool isFull() const;
    bool push(char c);
    bool pop(char& out);
    bool peek(char& out) const;
};

// Chapter 4: Array-Based Double Stack (used for postfix evaluation)
class DoubleStack {
private:
    double items[MAX_STACK];
    int top;

public:
    DoubleStack();
    bool isEmpty() const;
    bool isFull() const;
    bool push(double val);
    bool pop(double& out);
};

// Linked-List node for Undo/Redo status history
struct StackNode {
    StatusChangeRecord data;
    StackNode* next;
};

// Chapter 4: Dynamic Linked-List Stack (stores status changes for Undo/Redo)
class StatusActionStack {
private:
    StackNode* topPtr;
    int size;

public:
    StatusActionStack();
    ~StatusActionStack();

    void push(const StatusChangeRecord& rec);
    bool pop(StatusChangeRecord& outRec);
    bool peek(StatusChangeRecord& outRec) const;
    bool isEmpty() const;
    void makeEmpty();
    int getSize() const;
};

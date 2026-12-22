#pragma once

#include "models.h"

struct RecruiterNode {
    Recruiter data;
    RecruiterNode* next;
    RecruiterNode* prev;
};

class CircularRecruiterRing {
private:
    RecruiterNode* tail;
    RecruiterNode* cursor;
    int ringSize;

    RecruiterNode* findNode(int recruiterID) const;

public:
    CircularRecruiterRing();
    ~CircularRecruiterRing();

    CircularRecruiterRing(const CircularRecruiterRing&) = delete;
    CircularRecruiterRing& operator=(const CircularRecruiterRing&) = delete;

    bool isEmpty() const;
    int getSize() const;

    bool insertEnd(const Recruiter& r);
    bool deleteRecruiter(int recruiterID);
    Recruiter* assignNextRecruiter();

    void displayForward() const;
    void displayBackward() const;
};

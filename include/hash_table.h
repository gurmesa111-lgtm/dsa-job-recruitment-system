#pragma once

#include "models.h"

enum HashMethod {
    HASH_DIVISION,
    HASH_MIDSQUARE,
    HASH_FOLDING
};

enum SlotState {
    EMPTY,
    OCCUPIED,
    DELETED
};

struct HashNode {
    int key;
    Applicant* ptr;
    HashNode* next;
};

struct ClosedHashSlot {
    int key;
    Applicant* ptr;
    SlotState state;
};

class ApplicantHashTable {
private:
    int tableSize;
    HashNode** chainBuckets;
    ClosedHashSlot* linearTable;
    HashMethod method;
    int chainCount;
    int chainCollisions;
    int linearCount;
    int linearCollisions;

    int hashDivision(int key) const;
    int hashMidSquare(int key) const;
    int hashFolding(int key) const;

public:
    ApplicantHashTable(int size = 101, HashMethod m = HASH_DIVISION);
    ~ApplicantHashTable();

    ApplicantHashTable(const ApplicantHashTable&) = delete;
    ApplicantHashTable& operator=(const ApplicantHashTable&) = delete;

    // Time: O(d) where d is digit count of key | Space: O(1)
    int computeHash(int key) const;

    // Open Hashing (Separate Chaining) — Expected: O(1), Worst: O(n)
    bool insertChaining(int key, Applicant* ptr);
    Applicant* searchChaining(int key) const;
    bool removeChaining(int key);

    // Closed Hashing (Circular Linear Probing) — Expected: O(1), Worst: O(n)
    bool insertLinearProbing(int key, Applicant* ptr);
    Applicant* searchLinearProbing(int key) const;
    bool removeLinearProbing(int key);

    // Time: O(1) | Space: O(1)
    void displayHashStats() const;
};


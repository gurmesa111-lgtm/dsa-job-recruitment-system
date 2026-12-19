#include "../include/hash_table.h"

#include <cstdlib>
#include <iomanip>
#include <iostream>

ApplicantHashTable::ApplicantHashTable(int size, HashMethod m)
    : tableSize(size > 0 ? size : 101),
      chainBuckets(nullptr),
      linearTable(nullptr),
      method(m),
      chainCount(0),
      chainCollisions(0),
      linearCount(0),
      linearCollisions(0) {
    chainBuckets = new HashNode*[tableSize];
    linearTable = new ClosedHashSlot[tableSize];
    for (int i = 0; i < tableSize; ++i) {
        chainBuckets[i] = nullptr;
        linearTable[i] = {0, nullptr, EMPTY};
    }
}

ApplicantHashTable::~ApplicantHashTable() {
    for (int i = 0; i < tableSize; ++i) {
        HashNode* curr = chainBuckets[i];
        while (curr != nullptr) {
            HashNode* next = curr->next;
            delete curr;
            curr = next;
        }
    }
    delete[] chainBuckets;
    delete[] linearTable;
}

int ApplicantHashTable::hashDivision(int key) const {
    long long absKey = std::llabs(static_cast<long long>(key));
    return static_cast<int>(absKey % tableSize);
}

int ApplicantHashTable::hashMidSquare(int key) const {
    long long absKey = std::llabs(static_cast<long long>(key));
    long long sq = absKey * absKey;
    long long middle = (sq / 10) % 1000;
    return static_cast<int>(middle % tableSize);
}

int ApplicantHashTable::hashFolding(int key) const {
    long long absKey = std::llabs(static_cast<long long>(key));
    long long sum = 0;
    while (absKey > 0) {
        sum += absKey % 100;
        absKey /= 100;
    }
    return static_cast<int>(sum % tableSize);
}

int ApplicantHashTable::computeHash(int key) const {
    switch (method) {
        case HASH_MIDSQUARE:
            return hashMidSquare(key);
        case HASH_FOLDING:
            return hashFolding(key);
        case HASH_DIVISION:
        default:
            return hashDivision(key);
    }
}

bool ApplicantHashTable::insertChaining(int key, Applicant* ptr) {
    if (ptr == nullptr || searchChaining(key) != nullptr) {
        return false;
    }
    int idx = computeHash(key);
    if (chainBuckets[idx] != nullptr) {
        ++chainCollisions;
    }
    HashNode* node = new HashNode{key, ptr, chainBuckets[idx]};
    chainBuckets[idx] = node;
    ++chainCount;
    return true;
}

Applicant* ApplicantHashTable::searchChaining(int key) const {
    int idx = computeHash(key);
    HashNode* curr = chainBuckets[idx];
    while (curr != nullptr) {
        if (curr->key == key) {
            return curr->ptr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool ApplicantHashTable::removeChaining(int key) {
    int idx = computeHash(key);
    HashNode* curr = chainBuckets[idx];
    HashNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->key == key) {
            if (prev == nullptr) {
                chainBuckets[idx] = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            --chainCount;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

bool ApplicantHashTable::insertLinearProbing(int key, Applicant* ptr) {
    if (ptr == nullptr || linearCount >= tableSize) {
        return false;
    }
    if (searchLinearProbing(key) != nullptr) {
        return false;
    }

    int startIdx = computeHash(key);
    int firstDeleted = -1;

    for (int step = 0; step < tableSize; ++step) {
        int idx = (startIdx + step) % tableSize;
        if (linearTable[idx].state == EMPTY) {
            int target = (firstDeleted != -1) ? firstDeleted : idx;
            linearTable[target] = {key, ptr, OCCUPIED};
            ++linearCount;
            return true;
        }
        if (linearTable[idx].state == DELETED && firstDeleted == -1) {
            firstDeleted = idx;
        }
        ++linearCollisions;
    }

    if (firstDeleted != -1) {
        linearTable[firstDeleted] = {key, ptr, OCCUPIED};
        ++linearCount;
        return true;
    }
    return false;
}

Applicant* ApplicantHashTable::searchLinearProbing(int key) const {
    int startIdx = computeHash(key);
    for (int step = 0; step < tableSize; ++step) {
        int idx = (startIdx + step) % tableSize;
        if (linearTable[idx].state == EMPTY) {
            return nullptr;
        }
        if (linearTable[idx].state == OCCUPIED && linearTable[idx].key == key) {
            return linearTable[idx].ptr;
        }
    }
    return nullptr;
}

bool ApplicantHashTable::removeLinearProbing(int key) {
    int startIdx = computeHash(key);
    for (int step = 0; step < tableSize; ++step) {
        int idx = (startIdx + step) % tableSize;
        if (linearTable[idx].state == EMPTY) {
            return false;
        }
        if (linearTable[idx].state == OCCUPIED && linearTable[idx].key == key) {
            linearTable[idx].ptr = nullptr;
            linearTable[idx].state = DELETED;
            --linearCount;
            return true;
        }
    }
    return false;
}

void ApplicantHashTable::displayHashStats() const {
    double chainLoad = static_cast<double>(chainCount) / tableSize;
    double linearLoad = static_cast<double>(linearCount) / tableSize;
    cout << std::fixed << std::setprecision(3)
         << "Hash Table Stats (size=" << tableSize << ")\n"
         << "  Open Hashing (Chaining)       : items=" << chainCount
         << ", collisions=" << chainCollisions
         << ", loadFactor=" << chainLoad << "\n"
         << "  Closed Hashing (Linear Probe) : items=" << linearCount
         << ", collisions=" << linearCollisions
         << ", loadFactor=" << linearLoad << "\n";
}

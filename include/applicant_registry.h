#pragma once

#include "hash_table.h"
#include "models.h"

struct ApplicantNode {
    Applicant data;
    ApplicantNode* next;
    ApplicantNode* prev;
};

class ApplicantRegistry {
private:
    ApplicantNode* head;
    ApplicantNode* tail;
    int count;
    ApplicantHashTable indexByID;

    bool validateApplicant(const Applicant& a, bool checkDuplicate, int ignoreID = -1) const;
    bool emailExistsExcluding(const char* email, int ignoreID) const;
    ApplicantNode* findNodeByID(int applicantID) const;
    void unlinkAndDeleteNode(ApplicantNode* target);
    void printSingleApplicant(const Applicant& a, int pos) const;

public:
    ApplicantRegistry(int hashSize = 101, HashMethod method = HASH_DIVISION);
    ~ApplicantRegistry();

    ApplicantRegistry(const ApplicantRegistry&) = delete;
    ApplicantRegistry& operator=(const ApplicantRegistry&) = delete;

    // DLL insert operations — O(1) link update after O(1) expected ID validation
    bool registerApplicant(const Applicant& a);
    bool insertAtBeginning(const Applicant& a);
    bool insertAfterPosition(int pos, const Applicant& a);

    // Update & Delete — O(n) node locate, O(1) unlink & hash update
    bool updateApplicant(int applicantID, const Applicant& updated);
    bool deleteFirst();
    bool deleteLast();
    bool deleteApplicant(int applicantID);

    // Lookup & Export — findByID: O(1) expected | emailExists & exportToArray: O(n)
    Applicant* findByID(int applicantID) const;
    bool emailExists(const char* email) const;
    int exportToArray(Applicant* outArr[], int maxCap) const;
    int getCount() const;

    // Traversal — Time: O(n) | Space: O(1)
    void displayAllForward() const;
    void displayAllBackward() const;
    void displayIndexStats() const;
};

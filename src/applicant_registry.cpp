#include "../include/applicant_registry.h"

#include <cctype>
#include <cstring>
#include <iomanip>
#include <iostream>

namespace {

bool equalsIgnoreCase(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    while (*a != '\0' && *b != '\0') {
        if (std::tolower(static_cast<unsigned char>(*a)) !=
            std::tolower(static_cast<unsigned char>(*b))) {
            return false;
        }
        ++a;
        ++b;
    }
    return *a == '\0' && *b == '\0';
}

bool isBlank(const char* s) {
    if (s == nullptr || s[0] == '\0') {
        return true;
    }
    while (*s != '\0') {
        if (!std::isspace(static_cast<unsigned char>(*s))) {
            return false;
        }
        ++s;
    }
    return true;
}

}  // namespace

ApplicantRegistry::ApplicantRegistry(int hashSize, HashMethod method)
    : head(nullptr), tail(nullptr), count(0), indexByID(hashSize, method) {}

ApplicantRegistry::~ApplicantRegistry() {
    ApplicantNode* curr = head;
    while (curr != nullptr) {
        ApplicantNode* next = curr->next;
        delete curr;
        curr = next;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

bool ApplicantRegistry::emailExistsExcluding(const char* email, int ignoreID) const {
    ApplicantNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.applicantID != ignoreID &&
            equalsIgnoreCase(curr->data.email, email)) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool ApplicantRegistry::validateApplicant(const Applicant& a,
                                          bool checkDuplicate,
                                          int ignoreID) const {
    if (a.applicantID <= 0) {
        cout << "[Error] applicantID must be positive.\n";
        return false;
    }
    if (isBlank(a.fullName) || isBlank(a.email)) {
        cout << "[Error] fullName and email cannot be empty.\n";
        return false;
    }
    if (a.gpa < 0.0 || a.gpa > 4.0) {
        cout << "[Error] GPA must be between 0.0 and 4.0.\n";
        return false;
    }
    if (a.yearsExperience < 0) {
        cout << "[Error] yearsExperience cannot be negative.\n";
        return false;
    }
    if (a.skillCount < 0 || a.skillCount > MAX_SKILLS) {
        cout << "[Error] skillCount must be between 0 and " << MAX_SKILLS << ".\n";
        return false;
    }
    if (checkDuplicate && findByID(a.applicantID) != nullptr) {
        cout << "[Error] Duplicate applicantID: " << a.applicantID << "\n";
        return false;
    }
    if (emailExistsExcluding(a.email, ignoreID)) {
        cout << "[Error] Duplicate email: " << a.email << "\n";
        return false;
    }
    return true;
}

ApplicantNode* ApplicantRegistry::findNodeByID(int applicantID) const {
    ApplicantNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.applicantID == applicantID) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void ApplicantRegistry::unlinkAndDeleteNode(ApplicantNode* target) {
    if (target == nullptr) {
        return;
    }
    indexByID.removeChaining(target->data.applicantID);
    indexByID.removeLinearProbing(target->data.applicantID);

    if (target->prev != nullptr) {
        target->prev->next = target->next;
    } else {
        head = target->next;
    }

    if (target->next != nullptr) {
        target->next->prev = target->prev;
    } else {
        tail = target->prev;
    }

    delete target;
    --count;
}

bool ApplicantRegistry::registerApplicant(const Applicant& a) {
    if (!validateApplicant(a, true, -1)) {
        return false;
    }
    ApplicantNode* node = new ApplicantNode{a, nullptr, tail};
    if (tail == nullptr) {
        head = node;
        tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    indexByID.insertChaining(node->data.applicantID, &node->data);
    indexByID.insertLinearProbing(node->data.applicantID, &node->data);
    ++count;
    return true;
}

bool ApplicantRegistry::insertAtBeginning(const Applicant& a) {
    if (!validateApplicant(a, true, -1)) {
        return false;
    }
    ApplicantNode* node = new ApplicantNode{a, head, nullptr};
    if (head == nullptr) {
        head = node;
        tail = node;
    } else {
        head->prev = node;
        head = node;
    }
    indexByID.insertChaining(node->data.applicantID, &node->data);
    indexByID.insertLinearProbing(node->data.applicantID, &node->data);
    ++count;
    return true;
}

bool ApplicantRegistry::insertAfterPosition(int pos, const Applicant& a) {
    if (pos <= 0) {
        return insertAtBeginning(a);
    }
    if (pos >= count) {
        return registerApplicant(a);
    }
    if (!validateApplicant(a, true, -1)) {
        return false;
    }

    ApplicantNode* curr = head;
    for (int i = 1; i < pos && curr != nullptr; ++i) {
        curr = curr->next;
    }
    ApplicantNode* node = new ApplicantNode{a, curr->next, curr};
    if (curr->next != nullptr) {
        curr->next->prev = node;
    }
    curr->next = node;
    indexByID.insertChaining(node->data.applicantID, &node->data);
    indexByID.insertLinearProbing(node->data.applicantID, &node->data);
    ++count;
    return true;
}

bool ApplicantRegistry::updateApplicant(int applicantID, const Applicant& updated) {
    ApplicantNode* target = findNodeByID(applicantID);
    if (target == nullptr) {
        cout << "[Error] Applicant ID not found: " << applicantID << "\n";
        return false;
    }
    Applicant copy = updated;
    copy.applicantID = applicantID;
    if (!validateApplicant(copy, false, applicantID)) {
        return false;
    }
    target->data = copy;
    return true;
}

bool ApplicantRegistry::deleteFirst() {
    if (head == nullptr) {
        cout << "[Error] Registry is empty.\n";
        return false;
    }
    unlinkAndDeleteNode(head);
    return true;
}

bool ApplicantRegistry::deleteLast() {
    if (tail == nullptr) {
        cout << "[Error] Registry is empty.\n";
        return false;
    }
    unlinkAndDeleteNode(tail);
    return true;
}

bool ApplicantRegistry::deleteApplicant(int applicantID) {
    ApplicantNode* target = findNodeByID(applicantID);
    if (target == nullptr) {
        cout << "[Error] Applicant ID not found: " << applicantID << "\n";
        return false;
    }
    unlinkAndDeleteNode(target);
    return true;
}

Applicant* ApplicantRegistry::findByID(int applicantID) const {
    return indexByID.searchChaining(applicantID);
}

bool ApplicantRegistry::emailExists(const char* email) const {
    return emailExistsExcluding(email, -1);
}

int ApplicantRegistry::exportToArray(Applicant* outArr[], int maxCap) const {
    if (outArr == nullptr || maxCap <= 0) {
        return 0;
    }
    int exported = 0;
    ApplicantNode* curr = head;
    while (curr != nullptr && exported < maxCap) {
        outArr[exported++] = &curr->data;
        curr = curr->next;
    }
    return exported;
}

int ApplicantRegistry::getCount() const {
    return count;
}

void ApplicantRegistry::printSingleApplicant(const Applicant& a, int /*pos*/) const {
    cout << std::fixed << std::setprecision(2)
         << a.applicantID
         << setw(16) << a.fullName
         << setw(30) << a.email
         << setw(20)<< a.gpa
         << setw(10) << a.yearsExperience << "y"
         << setw(10)<< (a.isActive ? "Yes" : "No") << "\n";
}

void ApplicantRegistry::displayAllForward() const {
    if (head == nullptr) {
        cout << "(Registry is empty)\n";
        return;
    }
    cout << " Applicants (Forward, count=" << count << ") \n";
        cout<<"ID"<<setw(16)<<"Name"<<setw(30)<<"Email"<<setw(20)<<"GPA"<<setw(10)<<"Year of Experience"<<setw(10)<<"IsActive"<<endl;
    ApplicantNode* curr = head;
    int pos = 1;
    while (curr != nullptr) {
        printSingleApplicant(curr->data, pos++);
        curr = curr->next;
    }
}

void ApplicantRegistry::displayAllBackward() const {
    if (tail == nullptr) {
        cout << "(Registry is empty)\n";
        return;
    }
    cout << "Applicants (Backward, count=" << count << ")\n";
    ApplicantNode* curr = tail;
    int pos = count;
    while (curr != nullptr) {
        printSingleApplicant(curr->data, pos--);
        curr = curr->prev;
    }
}

void ApplicantRegistry::displayIndexStats() const {
    indexByID.displayHashStats();
}

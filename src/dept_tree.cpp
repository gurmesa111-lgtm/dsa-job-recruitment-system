
#include "dept_tree.h"
#include <iostream>
#include <cstring>

using namespace std;

DeptTreeNode::DeptTreeNode(const char* name)
    : vacCount(0), firstChild(nullptr), nextSibling(nullptr) {
    strncpy(deptName, name, sizeof(deptName) - 1);
    deptName[sizeof(deptName) - 1] = '\0';
}

DepartmentTree::DepartmentTree(const char* companyName)
    : root(new DeptTreeNode(companyName ? companyName : "TechCorp")) {}

DepartmentTree::~DepartmentTree() {
    destroyTree(root);
}

void DepartmentTree::destroyTree(DeptTreeNode* node) {
    if (!node) return;

    destroyTree(node->firstChild);
    destroyTree(node->nextSibling);
    delete node;
}

DeptTreeNode* DepartmentTree::findDept(
    DeptTreeNode* node, const char* name) const {

    if (!node || !name) return nullptr;
    if (strcmp(node->deptName, name) == 0) return node;

    DeptTreeNode* found = findDept(node->firstChild, name);
    if (found) return found;

    return findDept(node->nextSibling, name);
}

bool DepartmentTree::addDepartment(
    const char* parentDept, const char* newDept) {

    if (!parentDept || !newDept || newDept[0] == '\0')
        return false;

    if (findDept(root, newDept)) return false;

    DeptTreeNode* parent = findDept(root, parentDept);
    if (!parent) return false;

    DeptTreeNode* newNode = new DeptTreeNode(newDept);

    if (!parent->firstChild) {
        parent->firstChild = newNode;
    } else {
        DeptTreeNode* current = parent->firstChild;

        while (current->nextSibling)
            current = current->nextSibling;

        current->nextSibling = newNode;
    }

    return true;
}

bool DepartmentTree::attachVacancyToDept(
    const char* deptName, int vacancyID) {

    if (!deptName || vacancyID <= 0) return false;

    DeptTreeNode* dept = findDept(root, deptName);
    if (!dept || dept->vacCount >= 50) return false;

    for (int i = 0; i < dept->vacCount; i++) {
        if (dept->vacancyIDs[i] == vacancyID)
            return false;
    }

    dept->vacancyIDs[dept->vacCount++] = vacancyID;
    return true;
}

void DepartmentTree::printTree(
    DeptTreeNode* node, int depth) const {

    if (!node) return;

    for (int i = 0; i < depth * 2; i++)
        cout << ' ';

    cout << node->deptName;

    if (node->vacCount > 0) {
        cout << " [Vacancies: ";

        for (int i = 0; i < node->vacCount; i++) {
            cout << node->vacancyIDs[i];

            if (i < node->vacCount - 1) cout << ", ";
        }

        cout << "]";
    }

    cout << '\n';

    printTree(node->firstChild, depth + 1);
    printTree(node->nextSibling, depth);
}

void DepartmentTree::displayHierarchy() const {
    printTree(root, 0);
}

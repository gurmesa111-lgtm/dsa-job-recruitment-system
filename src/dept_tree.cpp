
#include "dept_tree.h"

#include <iostream>
#include <cstring>

using namespace std;

// Constructor for a department node.
DeptTreeNode::DeptTreeNode(const char* name)
    : vacCount(0),
      firstChild(nullptr),
      nextSibling(nullptr) {

    strncpy(deptName, name ? name : "Unnamed",
            sizeof(deptName) - 1);

    deptName[sizeof(deptName) - 1] = '\0';
}

// Constructor for the department tree.
DepartmentTree::DepartmentTree(const char* companyName)
    : root(new DeptTreeNode(
          companyName ? companyName : "TechCorp")) {}

// Destructor.
DepartmentTree::~DepartmentTree() {
    destroyTree(root);
}

// Recursively release all allocated nodes.
void DepartmentTree::destroyTree(DeptTreeNode* node) {
    if (!node)
        return;

    destroyTree(node->firstChild);
    destroyTree(node->nextSibling);

    delete node;
}

// Search for a department by name.
DeptTreeNode* DepartmentTree::findDept(
    DeptTreeNode* node,
    const char* name
) const {

    if (!node || !name)
        return nullptr;

    if (strcmp(node->deptName, name) == 0)
        return node;

    DeptTreeNode* found =
        findDept(node->firstChild, name);

    if (found)
        return found;

    return findDept(node->nextSibling, name);
}

// Add a new department under an existing parent.
bool DepartmentTree::addDepartment(
    const char* parentDept,
    const char* newDept
) {

    if (!parentDept || !newDept ||
        parentDept[0] == '\0' ||
        newDept[0] == '\0') {

        return false;
    }

    // Prevent names that cannot fit in deptName.
    if (strlen(newDept) >= sizeof(DeptTreeNode::deptName))
        return false;

    // Prevent duplicate departments.
    if (findDept(root, newDept))
        return false;

    // Find the parent department.
    DeptTreeNode* parent =
        findDept(root, parentDept);

    if (!parent)
        return false;

    DeptTreeNode* newNode =
        new DeptTreeNode(newDept);

    // Attach as the first child if empty.
    if (!parent->firstChild) {
        parent->firstChild = newNode;
    }
    else {
        // Otherwise append to the sibling list.
        DeptTreeNode* current = parent->firstChild;

        while (current->nextSibling)
            current = current->nextSibling;

        current->nextSibling = newNode;
    }

    return true;
}

// Attach a vacancy ID to a department.
bool DepartmentTree::attachVacancyToDept(
    const char* deptName,
    int vacancyID
) {

    if (!deptName || deptName[0] == '\0' ||
        vacancyID <= 0) {

        return false;
    }

    DeptTreeNode* dept =
        findDept(root, deptName);

    if (!dept)
        return false;

    // Prevent exceeding the fixed vacancy capacity.
    if (dept->vacCount >= 50)
        return false;

    // Prevent duplicate vacancy IDs.
    for (int i = 0; i < dept->vacCount; i++) {
        if (dept->vacancyIDs[i] == vacancyID)
            return false;
    }

    dept->vacancyIDs[dept->vacCount] = vacancyID;
    dept->vacCount++;

    return true;
}

// Display the department hierarchy recursively.
void DepartmentTree::printTree(
    DeptTreeNode* node,
    int depth
) const {

    if (!node)
        return;

    // Indentation represents hierarchy depth.
    for (int i = 0; i < depth * 2; i++)
        cout << ' ';

    cout << node->deptName;

    // Display vacancies associated with this department.
    if (node->vacCount > 0) {
        cout << " [Vacancies: ";

        for (int i = 0; i < node->vacCount; i++) {
            cout << node->vacancyIDs[i];

            if (i < node->vacCount - 1)
                cout << ", ";
        }

        cout << "]";
    }

    cout << '\n';

    // Display children and their siblings.
    printTree(node->firstChild, depth + 1);
    printTree(node->nextSibling, depth);
}

// Public hierarchy display function.
void DepartmentTree::displayHierarchy() const {
    printTree(root, 0);
}

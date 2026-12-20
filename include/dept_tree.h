#pragma once

struct DeptTreeNode {
    char deptName[40];
    int vacancyIDs[50];
    int vacCount;
    DeptTreeNode* firstChild;
    DeptTreeNode* nextSibling;

    explicit DeptTreeNode(const char* name);
};

class DepartmentTree {
private:
    DeptTreeNode* root;

    DeptTreeNode* findDept(
        DeptTreeNode* node, const char* name) const;

    void printTree(DeptTreeNode* node, int depth) const;
    void destroyTree(DeptTreeNode* node);

public:
    DepartmentTree(const char* companyName = "TechCorp");
    ~DepartmentTree();

    bool addDepartment(
        const char* parentDept, const char* newDept);

    bool attachVacancyToDept(
        const char* deptName, int vacancyID);

    void displayHierarchy() const;
};
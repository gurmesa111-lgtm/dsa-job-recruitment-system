
#include "bst.h"
#include "dept_tree.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

// Capture console output for traversal and hierarchy tests.
template <typename Function>
string captureOutput(Function function) {
    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());

    function();

    cout.rdbuf(oldBuffer);
    return output.str();
}

void testDepartmentTree() {
    cout << "Testing Department Tree...\n";

    DepartmentTree tree("TechCorp");

    assert(tree.addDepartment("TechCorp", "Engineering"));
    assert(tree.addDepartment("TechCorp", "HR"));
    assert(tree.addDepartment("Engineering", "Software"));

    // Duplicate and invalid department tests.
    assert(!tree.addDepartment("TechCorp", "Engineering"));
    assert(!tree.addDepartment("Unknown", "Finance"));
    assert(!tree.addDepartment("TechCorp", ""));

    // Vacancy attachment tests.
    assert(tree.attachVacancyToDept("Software", 101));
    assert(!tree.attachVacancyToDept("Software", 101));
    assert(!tree.attachVacancyToDept("Software", 0));
    assert(!tree.attachVacancyToDept("Unknown", 102));

    string hierarchy = captureOutput(
        [&tree]() { tree.displayHierarchy(); }
    );

    assert(hierarchy.find("TechCorp") != string::npos);
    assert(hierarchy.find("Engineering") != string::npos);
    assert(hierarchy.find("Software") != string::npos);
    assert(hierarchy.find("HR") != string::npos);
    assert(hierarchy.find("101") != string::npos);

    cout << "Department Tree tests PASSED.\n\n";
}

void testBSTInsertionAndSearch() {
    cout << "Testing BST insertion and search...\n";

    JobVacancy v50{};
    JobVacancy v30{};
    JobVacancy v70{};

    v50.vacancyID = 50;
    v30.vacancyID = 30;
    v70.vacancyID = 70;

    VacancyBST bst;

    assert(bst.insert(50, &v50));
    assert(bst.insert(30, &v30));
    assert(bst.insert(70, &v70));

    // Duplicate key must be rejected.
    assert(!bst.insert(50, &v50));

    // Null pointer and mismatched ID must be rejected.
    assert(!bst.insert(90, nullptr));

    JobVacancy mismatch{};
    mismatch.vacancyID = 99;
    assert(!bst.insert(90, &mismatch));

    assert(bst.search(50) == &v50);
    assert(bst.search(30) == &v30);
    assert(bst.search(70) == &v70);
    assert(bst.search(100) == nullptr);

    assert(bst.size() == 3);
    assert(bst.height() == 2);

    cout << "BST insertion and search tests PASSED.\n\n";
}

void testBSTTraversals() {
    cout << "Testing BST traversals...\n";

    JobVacancy vacancies[7]{};
    int ids[7] = {50, 30, 70, 20, 40, 60, 80};

    VacancyBST bst;

    for (int i = 0; i < 7; i++) {
        vacancies[i].vacancyID = ids[i];
        assert(bst.insert(ids[i], &vacancies[i]));
    }

    assert(
        captureOutput([&bst]() { bst.traversePreorder(); })
        == "50 30 20 40 70 60 80 \n"
    );

    assert(
        captureOutput([&bst]() { bst.traverseInorder(); })
        == "20 30 40 50 60 70 80 \n"
    );

    assert(
        captureOutput([&bst]() { bst.traversePostorder(); })
        == "20 40 30 60 80 70 50 \n"
    );

    assert(
        captureOutput([&bst]() { bst.traverseLevelOrder(); })
        == "50 30 70 20 40 60 80 \n"
    );

    assert(bst.size() == 7);
    assert(bst.height() == 3);

    cout << "BST traversal tests PASSED.\n\n";
}

void testBSTDeletionByCopying() {
    cout << "Testing BST deletion by copying...\n";

    JobVacancy vacancies[7]{};
    int ids[7] = {50, 30, 70, 20, 40, 60, 80};

    VacancyBST bst;

    for (int i = 0; i < 7; i++) {
        vacancies[i].vacancyID = ids[i];
        assert(bst.insert(ids[i], &vacancies[i]));
    }

    // Delete root with two children.
    assert(bst.remove(50, DELETE_BY_COPYING));

    assert(bst.search(50) == nullptr);
    assert(bst.size() == 6);

    assert(
        captureOutput([&bst]() { bst.traverseInorder(); })
        == "20 30 40 60 70 80 \n"
    );

    // Delete a leaf.
    assert(bst.remove(20, DELETE_BY_COPYING));

    // Missing key.
    assert(!bst.remove(999, DELETE_BY_COPYING));

    assert(bst.size() == 5);

    cout << "BST deletion-by-copying tests PASSED.\n\n";
}

void testBSTDeletionByMerging() {
    cout << "Testing BST deletion by merging...\n";

    JobVacancy vacancies[7]{};
    int ids[7] = {50, 30, 70, 20, 40, 60, 80};

    VacancyBST bst;

    for (int i = 0; i < 7; i++) {
        vacancies[i].vacancyID = ids[i];
        assert(bst.insert(ids[i], &vacancies[i]));
    }

    // Delete root with two children.
    assert(bst.remove(50, DELETE_BY_MERGING));

    assert(bst.search(50) == nullptr);
    assert(bst.size() == 6);

    assert(
        captureOutput([&bst]() { bst.traverseInorder(); })
        == "20 30 40 60 70 80 \n"
    );

    // Delete a node with one child.
    assert(bst.remove(70, DELETE_BY_MERGING));

    // Delete a leaf.
    assert(bst.remove(20, DELETE_BY_MERGING));

    assert(bst.size() == 4);

    // Invalid deletion strategy.
    assert(!bst.remove(30, static_cast<DeleteStrategy>(99)));

    cout << "BST deletion-by-merging tests PASSED.\n\n";
}

int main() {
    cout << "====================================\n";
    cout << " MEMBER 2 - DSA TEST SUITE\n";
    cout << "====================================\n\n";

    testDepartmentTree();
    testBSTInsertionAndSearch();
    testBSTTraversals();
    testBSTDeletionByCopying();
    testBSTDeletionByMerging();

    cout << "====================================\n";
    cout << " ALL MEMBER 2 TESTS PASSED!\n";
    cout << "====================================\n";

    return 0;
}

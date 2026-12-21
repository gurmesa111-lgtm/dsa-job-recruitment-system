
#include "vacancy_manager.h"
#include "bst.h"

#include <cassert>
#include <iostream>

using namespace std;

JobVacancy createVacancy(int id, const char* title) {
    JobVacancy vacancy{};

    vacancy.vacancyID = id;

    int i = 0;
    while (title[i] != '\0' && i < 59) {
        vacancy.title[i] = title[i];
        i++;
    }
    vacancy.title[i] = '\0';

    vacancy.isOpen = true;
    vacancy.openingsCount = 2;

    return vacancy;
}

void testInsertionAndSearch() {
    cout << "Testing insertion and search...\n";

    VacancyManager manager(2);

    JobVacancy v1 = createVacancy(101, "Software Engineer");
    JobVacancy v2 = createVacancy(102, "Data Analyst");

    assert(manager.isEmpty());
    assert(manager.addVacancy(v1));
    assert(manager.addVacancy(v2));

    assert(!manager.addVacancy(v1));
    assert(!manager.addVacancy(createVacancy(0, "Invalid")));

    assert(manager.getSize() == 2);
    assert(manager.findVacancy(101) != nullptr);
    assert(manager.findVacancy(102) != nullptr);
    assert(manager.findVacancy(999) == nullptr);

    cout << "Insertion and search PASSED.\n\n";
}

void testDynamicResizing() {
    cout << "Testing dynamic resizing...\n";

    VacancyManager manager(2);

    for (int i = 1; i <= 20; i++) {
        JobVacancy vacancy = createVacancy(
            1000 + i, "Test Vacancy"
        );

        assert(manager.addVacancy(vacancy));
    }

    assert(manager.getSize() == 20);
    assert(manager.getCapacity() >= 20);

    // Confirm that existing vacancy addresses remain stable.
    JobVacancy* original = manager.findVacancy(1001);

    for (int i = 21; i <= 40; i++) {
        JobVacancy vacancy = createVacancy(
            1000 + i, "Additional Vacancy"
        );

        assert(manager.addVacancy(vacancy));
    }

    assert(manager.findVacancy(1001) == original);
    assert(manager.getSize() == 40);

    cout << "Dynamic resizing PASSED.\n\n";
}

void testUpdateAndRemoval() {
    cout << "Testing update and removal...\n";

    VacancyManager manager;

    JobVacancy original = createVacancy(201, "Developer");
    JobVacancy updated = createVacancy(201, "Senior Developer");

    assert(manager.addVacancy(original));
    assert(manager.updateVacancy(201, updated));

    assert(manager.findVacancy(201) != nullptr);
    assert(manager.findVacancy(201)->title[0] == 'S');

    assert(!manager.updateVacancy(999, updated));

    assert(manager.removeVacancy(201));
    assert(!manager.removeVacancy(201));

    assert(manager.isEmpty());
    assert(manager.getSize() == 0);

    cout << "Update and removal PASSED.\n\n";
}

void testIndexAccess() {
    cout << "Testing index access...\n";

    VacancyManager manager;

    JobVacancy vacancy = createVacancy(301, "Tester");

    assert(manager.getVacancyAt(0) == nullptr);
    assert(manager.addVacancy(vacancy));

    assert(manager.getVacancyAt(0) != nullptr);
    assert(manager.getVacancyAt(0)->vacancyID == 301);

    assert(manager.getVacancyAt(-1) == nullptr);
    assert(manager.getVacancyAt(1) == nullptr);

    cout << "Index access PASSED.\n\n";
}

void testBSTIntegration() {
    cout << "Testing Vacancy Manager and BST integration...\n";

    VacancyManager manager;
    VacancyBST bst;

    JobVacancy vacancy = createVacancy(401, "Backend Engineer");

    assert(manager.addVacancy(vacancy));

    JobVacancy* stored = manager.findVacancy(401);

    assert(stored != nullptr);
    assert(bst.insert(401, stored));
    assert(bst.search(401) == stored);

    // Remove the BST node before deleting its vacancy object.
    assert(bst.remove(401));

    assert(manager.removeVacancy(401));
    assert(manager.findVacancy(401) == nullptr);

    cout << "BST integration PASSED.\n\n";
}

int main() {
    cout << "====================================\n";
    cout << " VACANCY MANAGER TEST SUITE\n";
    cout << "====================================\n\n";

    testInsertionAndSearch();
    testDynamicResizing();
    testUpdateAndRemoval();
    testIndexAccess();
    testBSTIntegration();

    cout << "====================================\n";
    cout << " ALL VACANCY MANAGER TESTS PASSED!\n";
    cout << "====================================\n";

    return 0;
}

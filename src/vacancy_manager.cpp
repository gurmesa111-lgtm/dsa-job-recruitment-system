
#include "vacancy_manager.h"

#include <iostream>
#include <cstring>
using namespace std;

// Constructor.
VacancyManager::VacancyManager(int initialCapacity)
    : capacity(initialCapacity > 0 ? initialCapacity : 10),
      count(0) {

    vacancies = new JobVacancy*[capacity];

    for (int i = 0; i < capacity; i++)
        vacancies[i] = nullptr;
}

// Destructor.
VacancyManager::~VacancyManager() {
    for (int i = 0; i < count; i++)
        delete vacancies[i];

    delete[] vacancies;
}

// Increase or decrease the internal array capacity.
void VacancyManager::resize(int newCapacity) {
    if (newCapacity < 1)
        return;

    JobVacancy** newArray = new JobVacancy*[newCapacity];

    for (int i = 0; i < newCapacity; i++)
        newArray[i] = nullptr;

    int limit = count < newCapacity ? count : newCapacity;

    for (int i = 0; i < limit; i++)
        newArray[i] = vacancies[i];

    delete[] vacancies;

    vacancies = newArray;
    capacity = newCapacity;
    count = limit;
}

// Find the array position of a vacancy ID.
int VacancyManager::findIndex(int vacancyID) const {
    for (int i = 0; i < count; i++) {
        if (vacancies[i]->vacancyID == vacancyID)
            return i;
    }

    return -1;
}

// Add a vacancy.
bool VacancyManager::addVacancy(const JobVacancy& vacancy) {
    if (vacancy.vacancyID <= 0)
        return false;

    if (findIndex(vacancy.vacancyID) != -1)
        return false;

    if (count == capacity)
        resize(capacity * 2);

    vacancies[count] = new JobVacancy(vacancy);
    count++;

    return true;
}

// Remove a vacancy by ID.
bool VacancyManager::removeVacancy(int vacancyID) {
    int index = findIndex(vacancyID);

    if (index == -1)
        return false;

    delete vacancies[index];

    for (int i = index; i < count - 1; i++)
        vacancies[i] = vacancies[i + 1];

    count--;
    vacancies[count] = nullptr;

    // Reduce capacity when the array is mostly empty.
    if (capacity > 10 && count <= capacity / 4) {
        int newCapacity = capacity / 2;

        if (newCapacity < 10)
            newCapacity = 10;

        resize(newCapacity);
    }

    return true;
}

// Update vacancy information while preserving its ID.
bool VacancyManager::updateVacancy(
    int vacancyID,
    const JobVacancy& updatedVacancy
) {
    int index = findIndex(vacancyID);

    if (index == -1 || updatedVacancy.vacancyID != vacancyID)
        return false;

    *vacancies[index] = updatedVacancy;

    return true;
}

// Search for a vacancy by ID.
JobVacancy* VacancyManager::findVacancy(int vacancyID) const {
    int index = findIndex(vacancyID);

    if (index == -1)
        return nullptr;

    return vacancies[index];
}

// Retrieve a vacancy using its array index.
JobVacancy* VacancyManager::getVacancyAt(int index) const {
    if (index < 0 || index >= count)
        return nullptr;

    return vacancies[index];
}

// Return the number of stored vacancies.
int VacancyManager::getSize() const {
    return count;
}

// Return the current array capacity.
int VacancyManager::getCapacity() const {
    return capacity;
}

// Check whether the list is empty.
bool VacancyManager::isEmpty() const {
    return count == 0;
}

// Display all vacancies.
void VacancyManager::displayVacancies() const {
    if (count == 0) {
        cout << "No vacancies available.\n";
        return;
    }

    cout << "\n========== JOB VACANCIES ==========\n";

    for (int i = 0; i < count; i++) {
        const JobVacancy* vacancy = vacancies[i];

        cout << "\nVacancy ID: " << vacancy->vacancyID;
        cout << "\nTitle: " << vacancy->title;
        cout << "\nDepartment: " << vacancy->department;
        cout << "\nRequired Education: "
             << vacancy->requiredEducation;
        cout << "\nMinimum GPA: " << vacancy->minGPA;
        cout << "\nMinimum Experience: "
             << vacancy->minExperience << " years";
        cout << "\nSalary Range: "
             << vacancy->salaryMin << " - "
             << vacancy->salaryMax;
        cout << "\nOpenings: " << vacancy->openingsCount;
        cout << "\nStatus: "
             << (vacancy->isOpen ? "Open" : "Closed");
        cout << "\n-----------------------------------\n";
    }
}

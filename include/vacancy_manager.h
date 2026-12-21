
#pragma once

#include "models.h"

class VacancyManager {
private:
    JobVacancy** vacancies;
    int capacity;
    int count;

    void resize(int newCapacity);
    int findIndex(int vacancyID) const;

public:
    explicit VacancyManager(int initialCapacity = 10);
    ~VacancyManager();

    // Prevent unsafe shallow copying.
    VacancyManager(const VacancyManager&) = delete;
    VacancyManager& operator=(const VacancyManager&) = delete;

    bool addVacancy(const JobVacancy& vacancy);
    bool removeVacancy(int vacancyID);
    bool updateVacancy(int vacancyID, const JobVacancy& updatedVacancy);

    JobVacancy* findVacancy(int vacancyID) const;
    JobVacancy* getVacancyAt(int index) const;

    int getSize() const;
    int getCapacity() const;
    bool isEmpty() const;

    void displayVacancies() const;
};

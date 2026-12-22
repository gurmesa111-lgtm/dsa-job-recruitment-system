#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include "models.h"

struct SearchStats {
    int index;
    int comparisons;
    double timeMs;
};

class SearchEngine {
public:

    int linearSearchApplicantByID(
        Applicant* arr[], int n, int keyID, int& comparisons);

    int linearSearchApplicantsBySkill(
        Applicant* arr[], int n, const char* skill,
        Applicant* results[], int maxRes);

    int linearSearchVacanciesByDept(
        JobVacancy* arr[], int n, const char* dept,
        JobVacancy* results[], int maxRes);

    
    int binarySearchApplicantByID(
        Applicant* sortedArr[], int n,
        int keyID, int& comparisons);

    int binarySearchVacancyByID(
        JobVacancy* sortedArr[], int n,
        int keyID, int& comparisons);

    int interpolationSearchByID(
        Applicant* sortedArr[], int n,
        int keyID, int& comparisons);

    int interpolationSearchByScore(
        Applicant* sortedArr[], int n,
        int targetScoreInt, int& comparisons);
};

#endif

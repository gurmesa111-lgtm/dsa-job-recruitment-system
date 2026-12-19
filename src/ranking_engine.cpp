#include "advanced_sorts.h"
#include "ranking_engine.h"
#include <cmath>
#include <cstring>
#include <stdexcept>

static int bonus(const char* level) {
    if (!std::strncmp(level, "PhD", 30)) return 15;
    if (!std::strncmp(level, "MSc", 30)) return 10;
    if (!std::strncmp(level, "BSc", 30)) return 5;
    if (!std::strncmp(level, "Diploma", 30)) return 2;
    return 0;
}

// O(required skills * applicant skills) time, O(1) space.
double RankingEngine::computeQualificationScore(const Applicant& applicant, const JobVacancy* vacancy) const {
    int required = 0;
    if (vacancy != nullptr) required = vacancy->reqSkillCount;
    if (!std::isfinite(applicant.gpa) || applicant.gpa < 0 || applicant.gpa > 4 || applicant.yearsExperience < 0 ||
        applicant.skillCount < 0 || applicant.skillCount > MAX_SKILLS || required < 0 || required > MAX_SKILLS)
        throw std::invalid_argument("Invalid applicant or vacancy data");
    int matches = 0;
    for (int i = 0; i < required; ++i) {
        if (!vacancy->requiredSkills[i][0]) continue;
        for (int j = 0; j < applicant.skillCount; ++j) {
            if (!std::strncmp(vacancy->requiredSkills[i], applicant.skills[j], 30)) {
                ++matches;
                break;
            }
        }
    }
    double fraction = 0;
    if (required > 0) fraction = double(matches) / required;
    int years = applicant.yearsExperience;
    if (years > 10) years = 10;
    return applicant.gpa / 4 * 40 + years * 3 + bonus(applicant.educationLevel) + fraction * 30;
}

// O(n*S^2 + sorting time), O(n) scratch scores. Validate before writing.
void RankingEngine::rankForVacancy(Applicant* applicants[], int n, const JobVacancy& vacancy,
                                   int choice, SortMetrics& metrics) {
    if (applicants == nullptr || n <= 0) return;
    if (choice < 1 || choice > 10) throw std::invalid_argument("Unknown sort");
    double* scores = new double[n];
    try {
        for (int i = 0; i < n; ++i) {
            if (applicants[i] != nullptr) scores[i] = computeQualificationScore(*applicants[i], &vacancy);
        }
    } catch (...) {
        delete[] scores;
        throw;
    }
    // Update records only after every score has been validated.
    for (int i = 0; i < n; ++i) {
        if (applicants[i] != nullptr) applicants[i]->qualificationScore = scores[i];
    }
    delete[] scores;
    metrics = {};
    switch (choice) {
        case 1: simpleSortByScore(applicants,n,metrics); break;
        case 2: bubbleSortByScore(applicants,n,metrics); break;
        case 3: selectionSortByScore(applicants,n,metrics); break;
        case 4: insertionSortByScore(applicants,n,metrics); break;
        case 5: binaryInsertionSortByScore(applicants,n,metrics); break;
        case 6: shellSortByScore(applicants,n,metrics); break;
        case 7: quickSortByScore(applicants,0,n-1,metrics); break;
        case 8:
            heapSortMax(applicants,n,metrics);
            for (int i = 0; i < n/2; ++i) {
                Applicant* temp = applicants[i];
                applicants[i] = applicants[n-1-i];
                applicants[n-1-i] = temp;
                ++metrics.swaps;
            }
            break;
        case 9: heapSortMin(applicants,n,metrics); break;
        case 10: mergeSortStable(applicants,0,n-1,metrics); break;
    }
}

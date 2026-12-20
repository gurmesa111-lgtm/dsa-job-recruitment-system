#pragma once
#include "simple_sorts.h"

class RankingEngine {
public:
    double computeQualificationScore(const Applicant& a, const JobVacancy* v = nullptr) const;
    void rankForVacancy(Applicant* arr[], int n, const JobVacancy& v, int algoChoice, SortMetrics& m);
    void displayTopKApplicants(Applicant* arr[], int n, int k);
};

#pragma once
#include "models.h"

struct SortMetrics { long comparisons = 0; long swaps = 0; };

void simpleSortByScore(Applicant* arr[], int n, SortMetrics& m);
void bubbleSortByScore(Applicant* arr[], int n, SortMetrics& m);
void selectionSortByScore(Applicant* arr[], int n, SortMetrics& m);
void insertionSortByScore(Applicant* arr[], int n, SortMetrics& m);
void binaryInsertionSortByScore(Applicant* arr[], int n, SortMetrics& m);
void pointerSortApplicants(const Applicant dataArr[], const Applicant* ptrs[], int n, SortMetrics& m);

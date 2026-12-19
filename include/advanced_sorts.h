#pragma once
#include "simple_sorts.h"

void shellSortByScore(Applicant* arr[], int n, SortMetrics& m);
void heapSortMax(Applicant* arr[], int n, SortMetrics& m);
void heapSortMin(Applicant* arr[], int n, SortMetrics& m);
void quickSortByScore(Applicant* arr[], int low, int high, SortMetrics& m);
void mergeSortStable(Applicant* arr[], int left, int right, SortMetrics& m);
void quickSortByID(Applicant* arr[], int low, int high);

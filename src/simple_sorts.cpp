#include "simple_sorts.h"

// A missing applicant always comes last.
static bool hasHigherScore(const Applicant* candidate, const Applicant* current)
{
    if (candidate == nullptr) {
        return false;
    }
    if (current == nullptr) {
        return true;
    }
    return candidate->qualificationScore > current->qualificationScore;
}

void simpleSortByScore(Applicant* list[], int n, SortMetrics& metrics)
{
    if (list == nullptr || n < 2) {
        return;
    }

    Applicant* temp;

    for (int i = 0; i <= n - 2; i++) {
        for (int j = i + 1; j <= n - 1; j++) {
            metrics.comparisons++;

            if (hasHigherScore(list[j], list[i])) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
                metrics.swaps++;
            }
        }
    }
}

void bubbleSortByScore(Applicant* list[], int n, SortMetrics& metrics)
{
    if (list == nullptr || n < 2) {
        return;
    }

    Applicant* temp;

    for (int i = n - 2; i >= 0; i--) {
        bool swapped = false;

        for (int j = 0; j <= i; j++) {
            metrics.comparisons++;

            if (hasHigherScore(list[j + 1], list[j])) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
                metrics.swaps++;
                swapped = true;
            }
        }

        // Stop if this pass made no changes.
        if (!swapped) {
            break;
        }
    }
}

void selectionSortByScore(Applicant* list[], int n, SortMetrics& metrics)
{
    if (list == nullptr || n < 2) {
        return;
    }

    Applicant* temp;

    for (int i = 0; i <= n - 2; i++) {
        int maxIndex = i;

        for (int j = i + 1; j <= n - 1; j++) {
            metrics.comparisons++;

            if (hasHigherScore(list[j], list[maxIndex])) {
                maxIndex = j;
            }
        }

        if (maxIndex != i) {
            temp = list[i];
            list[i] = list[maxIndex];
            list[maxIndex] = temp;
            metrics.swaps++;
        }
    }
}

// Insertion Sort: move lower scores right to make room for the key.
void insertionSortByScore(Applicant* list[], int n, SortMetrics& metrics)
{
    if (list == nullptr || n < 2) {
        return;
    }

    for (int i = 1; i < n; i++) {
        Applicant* key = list[i];
        int j = i - 1;

        while (j >= 0) {
            metrics.comparisons++;
            if (!hasHigherScore(key, list[j])) {
                break;
            }
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

// Binary Insertion Sort: find the position first, then shift pointers.
void binaryInsertionSortByScore(Applicant* list[], int n, SortMetrics& metrics)
{
    if (list == nullptr || n < 2) {
        return;
    }

    for (int i = 1; i < n; i++) {
        Applicant* key = list[i];
        int left = 0;
        int right = i - 1;

        while (left <= right) {
            int middle = left + (right - left) / 2;
            metrics.comparisons++;
            if (hasHigherScore(key, list[middle])) {
                right = middle - 1;
            } else {
                // Keep earlier applicants ahead when scores are equal.
                left = middle + 1;
            }
        }

        for (int j = i; j > left; j--) {
            list[j] = list[j - 1];
        }
        list[left] = key;
    }
}

// Pointer Sort: build a separate list of addresses and bubble-sort it.
void pointerSortApplicants(const Applicant data[], const Applicant* list[],
                           int n, SortMetrics& metrics)
{
    if (data == nullptr || list == nullptr || n <= 0) {
        return;
    }

    for (int i = 0; i < n; i++) {
        list[i] = &data[i];
    }

    for (int i = n - 2; i >= 0; i--) {
        bool swapped = false;
        for (int j = 0; j <= i; j++) {
            metrics.comparisons++;
            if (hasHigherScore(list[j + 1], list[j])) {
                const Applicant* temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
                metrics.swaps++;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

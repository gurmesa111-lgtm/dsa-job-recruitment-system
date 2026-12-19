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

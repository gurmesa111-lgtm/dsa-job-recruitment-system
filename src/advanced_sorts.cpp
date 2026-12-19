#include "advanced_sorts.h"

// Missing applicants come last. Count each comparison once.
static bool hasHigherScore(const Applicant* first, const Applicant* second,
                           SortMetrics& metrics)
{
    metrics.comparisons++;
    if (first == nullptr) {
        return false;
    }
    if (second == nullptr) {
        return true;
    }
    return first->qualificationScore > second->qualificationScore;
}

// Shell Sort: insertion sort with shrinking gaps.
void shellSortByScore(Applicant* list[], int n, SortMetrics& metrics)
{
    if (list == nullptr || n < 2) {
        return;
    }

    // Knuth gaps: 1, 4, 13, 40, ...
    int gap = 1;
    while (gap < n / 3) {
        gap = 3 * gap + 1;
    }

    while (gap >= 1) {
        for (int i = gap; i < n; i++) {
            Applicant* key = list[i];
            int j = i;

            // Shift lower scores right. Shifts are not swaps.
            while (j >= gap) {
                if (!hasHigherScore(key, list[j - gap], metrics)) {
                    break;
                }
                list[j] = list[j - gap];
                j = j - gap;
            }
            list[j] = key;
        }
        gap = (gap - 1) / 3;
    }
}

// Quick Sort: low and high are both included in the range.
void quickSortByScore(Applicant* list[], int low, int high, SortMetrics& metrics)
{
    if (list == nullptr || low < 0 || low >= high) {
        return;
    }

    int middle = low + (high - low) / 2;
    Applicant* pivot = list[middle];
    int left = low;
    int right = high;

    while (left <= right) {
        // Skip applicants already on the correct side of the pivot.
        while (left <= right && hasHigherScore(list[left], pivot, metrics)) {
            left++;
        }
        while (left <= right && hasHigherScore(pivot, list[right], metrics)) {
            right--;
        }

        if (left < right) {
            Applicant* temp = list[left];
            list[left] = list[right];
            list[right] = temp;
            metrics.swaps++;
        }
        // Move past equal scores too, so the loop always progresses.
        if (left <= right) {
            left++;
            right--;
        }
    }

    quickSortByScore(list, low, right, metrics);
    quickSortByScore(list, left, high, metrics);
}

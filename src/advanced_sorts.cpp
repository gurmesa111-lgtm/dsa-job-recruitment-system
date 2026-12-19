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

// Sort both halves, then merge them into the shared temporary array.
static void sortHalves(Applicant* list[], int left, int right,
                       Applicant* temp[], SortMetrics& metrics)
{
    if (left >= right) {
        return;
    }

    int middle = left + (right - left) / 2;
    sortHalves(list, left, middle, temp, metrics);
    sortHalves(list, middle + 1, right, temp, metrics);

    int i = left;
    int j = middle + 1;
    int k = 0;

    while (i <= middle && j <= right) {
        // Take the right applicant only if strictly higher. Left wins ties.
        if (hasHigherScore(list[j], list[i], metrics)) {
            temp[k] = list[j];
            j++;
        } else {
            temp[k] = list[i];
            i++;
        }
        k++;
    }

    // Copy the remaining applicants from either half.
    while (i <= middle) {
        temp[k] = list[i];
        i++;
        k++;
    }
    while (j <= right) {
        temp[k] = list[j];
        j++;
        k++;
    }

    for (int index = 0; index < k; index++) {
        list[left + index] = temp[index];
    }
}

void mergeSortStable(Applicant* list[], int left, int right, SortMetrics& metrics)
{
    if (list == nullptr || left < 0 || left >= right) {
        return;
    }

    // Allocate one array of pointers for the entire sort.
    int size = right - left + 1;
    Applicant** temp = new Applicant*[size];
    sortHalves(list, left, right, temp, metrics);
    delete[] temp;
}

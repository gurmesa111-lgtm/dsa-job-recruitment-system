#include "ranking_engine.h"
#include <iostream>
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

static void exchangePointers(Applicant* list[], int a, int b, SortMetrics& metrics)
{
    Applicant* temp = list[a];
    list[a] = list[b];
    list[b] = temp;
    metrics.swaps++;
}

// Move the parent down until the Max Heap property is restored.
static void heapifyMax(Applicant* list[], int size, int parent, SortMetrics& metrics)
{
    while (parent < size / 2) {
        int left = 2 * parent + 1;
        int right = left + 1;
        int largest = parent;

        if (hasHigherScore(list[left], list[largest], metrics)) {
            largest = left;
        }
        if (right < size && hasHigherScore(list[right], list[largest], metrics)) {
            largest = right;
        }
        if (largest == parent) {
            break;
        }
        exchangePointers(list, parent, largest, metrics);
        parent = largest;
    }
}

static void buildHeapMax(Applicant* list[], int n, SortMetrics& metrics)
{
    // Start at the last parent and finish at the root.
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyMax(list, n, i, metrics);
    }
}

void heapSortMax(Applicant* list[], int n, SortMetrics& metrics)
{
    if (list == nullptr || n < 2) {
        return;
    }
    buildHeapMax(list, n, metrics);
    // Place the largest remaining element at the end of the heap.
    for (int end = n - 1; end > 0; end--) {
        exchangePointers(list, 0, end, metrics);
        heapifyMax(list, end, 0, metrics);
    }
}

// Move the parent down until the Min Heap property is restored.
static void heapifyMin(Applicant* list[], int size, int parent, SortMetrics& metrics)
{
    while (parent < size / 2) {
        int left = 2 * parent + 1;
        int right = left + 1;
        int smallest = parent;

        if (hasHigherScore(list[smallest], list[left], metrics)) {
            smallest = left;
        }
        if (right < size && hasHigherScore(list[smallest], list[right], metrics)) {
            smallest = right;
        }
        if (smallest == parent) {
            break;
        }
        exchangePointers(list, parent, smallest, metrics);
        parent = smallest;
    }
}

static void buildHeapMin(Applicant* list[], int n, SortMetrics& metrics)
{
    // Start at the last parent and finish at the root.
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyMin(list, n, i, metrics);
    }
}

void heapSortMin(Applicant* list[], int n, SortMetrics& metrics)
{
    if (list == nullptr || n < 2) {
        return;
    }
    buildHeapMin(list, n, metrics);
    // Place the smallest remaining element at the end of the heap.
    for (int end = n - 1; end > 0; end--) {
        exchangePointers(list, 0, end, metrics);
        heapifyMin(list, end, 0, metrics);
    }
}
void RankingEngine::displayTopKApplicants(Applicant* applicants[], int n, int k) {
    if (applicants == nullptr || n <= 0 || k <= 0) return;
    // Copy pointers so removing winners does not change the caller's array.
    Applicant** heap = new Applicant*[n];
    int size = 0;
    for (int i = 0; i < n; ++i) {
        if (applicants[i] != nullptr) {
            heap[size] = applicants[i];
            ++size;
        }
    }
    SortMetrics metrics;
    buildHeapMax(heap, size, metrics);
    try {
        while (size > 0 && k > 0) {
            Applicant* best = heap[0];
            std::cout << best->applicantID << " " << best->qualificationScore << '\n';
            --size;
            heap[0] = heap[size];
            heapifyMax(heap, size, 0, metrics);
            --k;
        }
    } catch (...) {
        // Release the array even if printing fails.
        delete[] heap;
        throw;
    }
    delete[] heap;
}

// Keep missing applicants after all valid IDs.
static bool hasLowerID(const Applicant* first, const Applicant* second)
{
    if (first == nullptr) {
        return false;
    }
    if (second == nullptr) {
        return true;
    }
    return first->applicantID < second->applicantID;
}

// Member 4 searches ascending IDs. Both bounds are inclusive.
// Average O(n log n), worst O(n^2). Only pointers change positions.
void quickSortByID(Applicant* list[], int low, int high)
{
    if (list == nullptr || low < 0 || low >= high) {
        return;
    }

    int left = low;
    int right = high;
    Applicant* pivot = list[low + (high - low) / 2];

    while (left <= right) {
        while (left <= right && hasLowerID(list[left], pivot)) {
            left++;
        }
        while (left <= right && hasLowerID(pivot, list[right])) {
            right--;
        }
        if (left <= right) {
            Applicant* temp = list[left];
            list[left] = list[right];
            list[right] = temp;
            // Advance even when IDs are equal.
            left++;
            right--;
        }
    }

    quickSortByID(list, low, right);
    quickSortByID(list, left, high);
}

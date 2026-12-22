
#include "search_engine.h"

#include <cstring>
#include <cctype>
#include <algorithm>

// Helper function: case-insensitive comparison
bool equalIgnoreCase(const char* a, const char* b) {
    if (a == nullptr || b == nullptr)
        return false;

    while (*a && *b) {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b)) {
            return false;
        }

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

// Helper function: case-insensitive substring search
bool containsIgnoreCase(const char* text, const char* keyword) {
    if (!text || !keyword || keyword[0] == '\0')
        return false;

    int textLen = strlen(text);
    int keyLen = strlen(keyword);

    if (keyLen > textLen)
        return false;

    for (int i = 0; i <= textLen - keyLen; i++) {
        int j = 0;

        while (j < keyLen &&
               tolower((unsigned char)text[i + j]) ==
               tolower((unsigned char)keyword[j])) {
            j++;
        }

        if (j == keyLen)
            return true;
    }

    return false;
}

// ==================================================
// 1. LINEAR SEARCH: Applicant by ID
// ==================================================

int SearchEngine::linearSearchApplicantByID(
    Applicant* arr[], int n, int keyID, int& comparisons) {

    comparisons = 0;

    if (arr == nullptr || n <= 0)
        return -1;

    for (int i = 0; i < n; i++) {

        if (arr[i] == nullptr)
            continue;

        comparisons++;

        if (arr[i]->applicantID == keyID)
            return i;
    }

    return -1;
}

// ==================================================
// 2. LINEAR SEARCH: Applicants by Skill
// ==================================================

int SearchEngine::linearSearchApplicantsBySkill(
    Applicant* arr[], int n, const char* skill,
    Applicant* results[], int maxRes) {

    if (!arr || !results || !skill || n <= 0 || maxRes <= 0)
        return 0;

    int count = 0;

    for (int i = 0; i < n && count < maxRes; i++) {

        if (arr[i] == nullptr)
            continue;

        for (int j = 0; j < arr[i]->skillCount; j++) {

            if (equalIgnoreCase(arr[i]->skills[j], skill)) {

                results[count] = arr[i];
                count++;

                break;
            }
        }
    }

    return count;
}

// ==================================================
// 3. LINEAR SEARCH: Vacancies by Department
// ==================================================

int SearchEngine::linearSearchVacanciesByDept(
    JobVacancy* arr[], int n, const char* dept,
    JobVacancy* results[], int maxRes) {

    if (!arr || !results || !dept || n <= 0 || maxRes <= 0)
        return 0;

    int count = 0;

    for (int i = 0; i < n && count < maxRes; i++) {

        if (arr[i] == nullptr)
            continue;

        if (containsIgnoreCase(arr[i]->department, dept)) {

            results[count] = arr[i];
            count++;
        }
    }

    return count;
}

// ==================================================
// 4. BINARY SEARCH: Applicant by ID
// Array MUST be sorted by applicantID ascending.
// ==================================================

int SearchEngine::binarySearchApplicantByID(
    Applicant* sortedArr[], int n,
    int keyID, int& comparisons) {

    comparisons = 0;

    if (!sortedArr || n <= 0)
        return -1;

    int low = 0;
    int high = n - 1;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        if (!sortedArr[mid]) {
            // This implementation expects a contiguous,
            // non-null sorted array.
            return -1;
        }

        comparisons++;

        if (sortedArr[mid]->applicantID == keyID)
            return mid;

        else if (keyID < sortedArr[mid]->applicantID)
            high = mid - 1;

        else
            low = mid + 1;
    }

    return -1;
}

// ==================================================
// 5. BINARY SEARCH: Vacancy by ID
// Array MUST be sorted by vacancyID ascending.
// ==================================================

int SearchEngine::binarySearchVacancyByID(
    JobVacancy* sortedArr[], int n,
    int keyID, int& comparisons) {

    comparisons = 0;

    if (!sortedArr || n <= 0)
        return -1;

    int low = 0;
    int high = n - 1;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        if (!sortedArr[mid])
            return -1;

        comparisons++;

        if (sortedArr[mid]->vacancyID == keyID)
            return mid;

        else if (keyID < sortedArr[mid]->vacancyID)
            high = mid - 1;

        else
            low = mid + 1;
    }

    return -1;
}

// ==================================================
// 6. INTERPOLATION SEARCH: Applicant by ID
// Array MUST be sorted by applicantID ascending.
// ==================================================

int SearchEngine::interpolationSearchByID(
    Applicant* sortedArr[], int n,
    int keyID, int& comparisons) {

    comparisons = 0;

    if (!sortedArr || n <= 0)
        return -1;

    int low = 0;
    int high = n - 1;

    while (low <= high &&
           sortedArr[low] != nullptr &&
           sortedArr[high] != nullptr &&
           keyID >= sortedArr[low]->applicantID &&
           keyID <= sortedArr[high]->applicantID) {

        int lowID = sortedArr[low]->applicantID;
        int highID = sortedArr[high]->applicantID;

        // Prevent division by zero.
        if (lowID == highID) {

            comparisons++;

            if (lowID == keyID)
                return low;

            return -1;
        }

        // Interpolation probe formula.
        double fraction =
            (double)(keyID - lowID) /
            (highID - lowID);

        int pos = low + (int)((high - low) * fraction);

        comparisons++;

        if (sortedArr[pos]->applicantID == keyID)
            return pos;

        if (sortedArr[pos]->applicantID < keyID)
            low = pos + 1;

        else
            high = pos - 1;
    }

    return -1;
}

// ==================================================
// 7. INTERPOLATION SEARCH: Qualification Score
//
// qualificationScore is stored as double.
// Convert it into an integer scaled by 100.
// Example: 85.50 becomes 8550.
// ==================================================

int SearchEngine::interpolationSearchByScore(
    Applicant* sortedArr[], int n,
    int targetScoreInt, int& comparisons) {

    comparisons = 0;

    if (!sortedArr || n <= 0)
        return -1;

    int low = 0;
    int high = n - 1;

    while (low <= high &&
           sortedArr[low] != nullptr &&
           sortedArr[high] != nullptr) {

        int lowScore =
            (int)(sortedArr[low]->qualificationScore * 100 + 0.5);

        int highScore =
            (int)(sortedArr[high]->qualificationScore * 100 + 0.5);

        if (targetScoreInt < lowScore ||
            targetScoreInt > highScore)
            break;

        // Prevent division by zero.
        if (lowScore == highScore) {

            comparisons++;

            if (lowScore == targetScoreInt)
                return low;

            return -1;
        }

        double fraction =
            (double)(targetScoreInt - lowScore) /
            (highScore - lowScore);

        int pos = low + (int)((high - low) * fraction);

        int currentScore =
            (int)(sortedArr[pos]->qualificationScore * 100 + 0.5);

        comparisons++;

        if (currentScore == targetScoreInt)
            return pos;

        if (currentScore < targetScoreInt)
            low = pos + 1;

        else
            high = pos - 1;
    }

    return -1;
}

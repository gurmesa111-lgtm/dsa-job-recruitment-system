#include "ranking_engine.h"
#include "advanced_sorts.h"
#include <cassert>
#include <cstring>
#include <sstream>
#include <iostream>
std::string output(RankingEngine& engine, Applicant* p[], int k) {
    std::ostringstream out;
    std::streambuf* old = std::cout.rdbuf(out.rdbuf());
    try {
        engine.displayTopKApplicants(p, 10, k);
    } catch (...) {
        std::cout.rdbuf(old);
        throw;
    }
    std::cout.rdbuf(old);
    return out.str();
}

void reset(Applicant data[], Applicant* p[], const int scores[], SortMetrics& m) {
    m = {};
    for (int i = 0; i < 10; ++i) {
        data[i].applicantID = 10 - i;
        data[i].qualificationScore = scores[i];
        p[i] = &data[i];
    }
}

void checkOrder(Applicant* p[], const int expected[], bool ascending) {
    for (int i = 0; i < 10; ++i) {
        int index = i;
        if (ascending) index = 9 - i;
        assert(p[i]->qualificationScore == expected[index]);
    }
}

int main() {
    SortMetrics m;
    assert(!m.comparisons && !m.swaps);
    RankingEngine engine;
    Applicant candidate{};
    candidate.gpa = 4;
    candidate.yearsExperience = 12;
    std::strcpy(candidate.educationLevel, "MSc");
    assert(engine.computeQualificationScore(candidate) == 80);
    JobVacancy job{};
    job.reqSkillCount = 2;
    std::strcpy(job.requiredSkills[0], "SQL");
    std::strcpy(job.requiredSkills[1], "C++");
    candidate.skillCount = 1;
    std::strcpy(candidate.skills[0], "SQL");
    assert(engine.computeQualificationScore(candidate, &job) == 95);
    Applicant data[10]{};
    int scores[] = {4,1,9,2,9,5,8,3,7,6};
    int expected[] = {9,9,8,7,6,5,4,3,2,1};
    Applicant* p[10];

    reset(data, p, scores, m);
    simpleSortByScore(p, 10, m);
    assert(m.comparisons > 0);
    checkOrder(p, expected, false);
    simpleSortByScore(nullptr, 0, m);
    simpleSortByScore(p, -1, m);
    simpleSortByScore(p, 1, m);

    reset(data, p, scores, m);
    bubbleSortByScore(p, 10, m);
    assert(m.comparisons > 0);
    checkOrder(p, expected, false);
    bubbleSortByScore(nullptr, 0, m);
    bubbleSortByScore(p, -1, m);
    bubbleSortByScore(p, 1, m);

    reset(data, p, scores, m);
    selectionSortByScore(p, 10, m);
    assert(m.comparisons > 0);
    checkOrder(p, expected, false);
    selectionSortByScore(nullptr, 0, m);
    selectionSortByScore(p, -1, m);
    selectionSortByScore(p, 1, m);
    assert(m.swaps <= 9);
    reset(data, p, scores, m);
    for (int i = 0; i < 10; ++i) data[i].qualificationScore = i;
    selectionSortByScore(p, 10, m);
    assert(m.swaps <= 9);

    reset(data, p, scores, m);
    insertionSortByScore(p, 10, m);
    assert(m.comparisons > 0);
    checkOrder(p, expected, false);
    insertionSortByScore(nullptr, 0, m);
    insertionSortByScore(p, -1, m);
    insertionSortByScore(p, 1, m);

    reset(data, p, scores, m);
    binaryInsertionSortByScore(p, 10, m);
    assert(m.comparisons > 0);
    checkOrder(p, expected, false);
    binaryInsertionSortByScore(nullptr, 0, m);
    binaryInsertionSortByScore(p, -1, m);
    binaryInsertionSortByScore(p, 1, m);
    reset(data, p, scores, m);
    const Applicant* view[10];
    pointerSortApplicants(data, view, 10, m);
    for (int i = 0; i < 10; ++i) {
        assert(view[i]->qualificationScore == expected[i]);
        assert(data[i].qualificationScore == scores[i] && data[i].applicantID == 10-i);
    }

    // Commit 5: start each algorithm with the same unsorted scores.
    reset(data, p, scores, m);
    shellSortByScore(p, 10, m);
    checkOrder(p, expected, false);
    assert(m.comparisons > 0);

    reset(data, p, scores, m);
    quickSortByScore(p, 0, 9, m);
    checkOrder(p, expected, false);
    assert(m.comparisons > 0);

    shellSortByScore(nullptr, 0, m);
    quickSortByScore(nullptr, 0, -1, m);
    Applicant* missing[] = {nullptr, &data[0], nullptr};
    shellSortByScore(missing, 3, m);
    assert(missing[0] == &data[0]);
    missing[0] = nullptr;
    missing[2] = &data[0];
    quickSortByScore(missing, 0, 2, m);
    assert(missing[0] == &data[0]);

    // Commit 6: descending scores and stable ties across the two halves.
    reset(data, p, scores, m);
    mergeSortStable(p, 0, 9, m);
    checkOrder(p, expected, false);
    assert(m.comparisons > 0 && m.swaps == 0);

    Applicant* tied[] = {&data[4], nullptr, &data[2]};
    mergeSortStable(tied, 0, 2, m);
    assert(tied[0] == &data[4]);
    assert(tied[1] == &data[2]);
    assert(tied[2] == nullptr);
    mergeSortStable(nullptr, 0, 1, m);
    mergeSortStable(p, 0, -1, m);
    mergeSortStable(p, 0, 0, m);

    reset(data, p, scores, m);
    heapSortMax(p, 10, m);
    checkOrder(p, expected, true);
    assert(m.comparisons > 0 && m.swaps > 0);
    heapSortMax(nullptr, 3, m);
    heapSortMax(p, 0, m);
    heapSortMax(p, 1, m);

    reset(data, p, scores, m);
    heapSortMin(p, 10, m);
    checkOrder(p, expected, false);
    assert(m.comparisons > 0 && m.swaps > 0);
    heapSortMin(nullptr, 3, m);
    heapSortMin(p, 0, m);
    heapSortMin(p, 1, m);

    Applicant* mixed[] = {&data[0], nullptr, &data[2]};
    heapSortMax(mixed, 3, m);
    assert(mixed[0] == nullptr && mixed[1] == &data[0] && mixed[2] == &data[2]);
    heapSortMin(mixed, 3, m);
    assert(mixed[0] == &data[2] && mixed[1] == &data[0] && mixed[2] == nullptr);
    reset(data, p, scores, m);
    std::string result = output(engine, p, 3);
    assert(result == "8 9\n6 9\n4 8\n" || result == "6 9\n8 9\n4 8\n");
    assert(output(engine, p, 0).empty());
    std::istringstream all(output(engine, p, 12));
    int id, score;
    for (int value : expected) assert((all >> id >> score) && score == value);
    assert(!(all >> id));
    assert(p[0] == &data[0]);
    for (int choice = 1; choice <= 10; ++choice) {
        Applicant* group[] = {nullptr, &data[0], &candidate};
        engine.rankForVacancy(group,3,job,choice,m);
        assert(group[0] == &candidate && candidate.qualificationScore == 95 && !group[2]);
    }

    // Reverse IDs, then already sorted IDs. Records must not change.
    reset(data, p, scores, m);
    for (int pass = 0; pass < 2; pass++) {
        quickSortByID(p, 0, 9);
        for (int i = 0; i < 10; i++) {
            assert(p[i] == &data[9 - i]);
            assert(data[i].applicantID == 10 - i);
            assert(data[i].qualificationScore == scores[i]);
        }
    }

    Applicant* section[] = {p[9], p[5], nullptr, p[1], p[0]};
    quickSortByID(section, 1, 3);
    assert(section[0] == p[9] && section[4] == p[0]);
    assert(section[1] == p[1] && section[2] == p[5] && !section[3]);

    Applicant duplicate = *p[1];
    Applicant* ties[] = {p[1], &duplicate, p[0]};
    quickSortByID(ties, 0, 2);
    assert(ties[0] == p[0]);
    assert(ties[1]->applicantID == 2 && ties[2]->applicantID == 2);
    assert(ties[1] != ties[2]);
    quickSortByID(nullptr, 0, 1);
    quickSortByID(p, 0, -1);
    quickSortByID(p, 0, 0);
    assert(p[0] == &data[9]);
}

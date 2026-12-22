
#include <iostream>
#include <cstring>

#include "search_engine.h"
#include "matching_graph.h"

using namespace std;

int main() {

    SearchEngine search;

    Applicant applicants[32] = {};

    Applicant* appPointers[32];

    for (int i = 0; i < 32; i++) {

        applicants[i].applicantID = 1001 + i;

        sprintf(
            applicants[i].fullName,
            "Applicant %d",
            i + 1
        );

        applicants[i].qualificationScore =
            60.0 + i;

        applicants[i].isActive = true;

        appPointers[i] = &applicants[i];
    }

    cout << "\n===== LINEAR SEARCH =====\n";

    int comparisons = 0;

    int result = search.linearSearchApplicantByID(
        appPointers,
        32,
        1032,
        comparisons
    );

    cout << "Result index: " << result << endl;

    cout << "Comparisons: "
         << comparisons << endl;

    cout << "\n===== BINARY SEARCH =====\n";

    result = search.binarySearchApplicantByID(
        appPointers,
        32,
        1032,
        comparisons
    );

    cout << "Result index: " << result << endl;

    cout << "Comparisons: "
         << comparisons << endl;

    cout << "\n===== INTERPOLATION SEARCH =====\n";

    result = search.interpolationSearchByID(
        appPointers,
        32,
        1032,
        comparisons
    );

    cout << "Result index: " << result << endl;

    cout << "Comparisons: "
         << comparisons << endl;

    cout << "\n===== SCORE INTERPOLATION =====\n";

    result = search.interpolationSearchByScore(
        appPointers,
        32,
        9100,
        comparisons
    );

    cout << "Result index: " << result << endl;

    cout << "Comparisons: "
         << comparisons << endl;

    cout << "\n===== SEARCH BY SKILL =====\n";

    strcpy(applicants[0].skills[0], "C++");
    applicants[0].skillCount = 1;

    strcpy(applicants[1].skills[0], "Python");
    applicants[1].skillCount = 1;

    strcpy(applicants[2].skills[0], "C++");
    applicants[2].skillCount = 1;

    Applicant* results[32];

    int found = search.linearSearchApplicantsBySkill(
        appPointers,
        32,
        "C++",
        results,
        32
    );

    cout << "Applicants with C++: "
         << found << endl;

    cout << "\n===== MATCHING GRAPH =====\n";

    Applicant graphApps[3] = {};

    Applicant* graphAppPointers[3];

    strcpy(graphApps[0].fullName, "Gemechu");
    graphApps[0].applicantID = 1001;
    graphApps[0].isActive = true;
    graphApps[0].skillCount = 2;

    strcpy(graphApps[0].skills[0], "C++");
    strcpy(graphApps[0].skills[1], "DSA");

    strcpy(graphApps[1].fullName, "Abebe");
    graphApps[1].applicantID = 1002;
    graphApps[1].isActive = true;
    graphApps[1].skillCount = 2;

    strcpy(graphApps[1].skills[0], "SQL");
    strcpy(graphApps[1].skills[1], "Python");

    strcpy(graphApps[2].fullName, "Hana");
    graphApps[2].applicantID = 1003;
    graphApps[2].isActive = true;
    graphApps[2].skillCount = 2;

    strcpy(graphApps[2].skills[0], "C++");
    strcpy(graphApps[2].skills[1], "Python");

    for (int i = 0; i < 3; i++)
        graphAppPointers[i] = &graphApps[i];

    JobVacancy vacancies[2] = {};

    JobVacancy* vacancyPointers[2];

    vacancies[0].vacancyID = 2001;

    strcpy(
        vacancies[0].title,
        "Software Developer"
    );

    vacancies[0].isOpen = true;
    vacancies[0].openingsCount = 2;
    vacancies[0].reqSkillCount = 2;

    strcpy(
        vacancies[0].requiredSkills[0],
        "C++"
    );

    strcpy(
        vacancies[0].requiredSkills[1],
        "DSA"
    );

    vacancies[1].vacancyID = 2002;

    strcpy(
        vacancies[1].title,
        "Database Developer"
    );

    vacancies[1].isOpen = true;
    vacancies[1].openingsCount = 1;
    vacancies[1].reqSkillCount = 2;

    strcpy(
        vacancies[1].requiredSkills[0],
        "SQL"
    );

    strcpy(
        vacancies[1].requiredSkills[1],
        "Python"
    );

    vacancyPointers[0] = &vacancies[0];
    vacancyPointers[1] = &vacancies[1];

    MatchingGraph graph;

    graph.rebuildFromRegistry(
        graphAppPointers,
        3,
        vacancyPointers,
        2
    );

    graph.displayAdjacencyList();

    graph.displayAdjacencyMatrixSummary();

    cout << "\n===== BFS RECOMMENDATION =====\n";

    graph.bfsRecommendVacanciesForApplicant(1001);

    cout << "\n===== DFS PATH =====\n";

    graph.dfsFindSkillPath(1001, 2001);

    cout << "\n===== NON-EXISTING PATH =====\n";

    graph.dfsFindSkillPath(1002, 2001);

    cout << "\n===== ALL TESTS COMPLETED =====\n";

    return 0;
}

#include <iostream>
#include <limits>
#include "advanced_sorts.h"
#include "applicant_registry.h"
#include "application_queue.h"
#include "benchmark.h"
#include "bst.h"
#include "circular_recruiter.h"
#include "dept_tree.h"
#include "expression_eval.h"
#include "matching_graph.h"
#include "models.h"
#include "priority_scheduler.h"
#include "ranking_engine.h"
#include "search_engine.h"
#include "simple_sorts.h"
#include "status_manager.h"
#include "vacancy_manager.h"

using namespace std;

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static void copyText(char dst[], const char* src, int maxLen) {
    int i = 0;
    if (src != nullptr) {
        while (src[i] != '\0' && i < maxLen - 1) { dst[i] = src[i]; i++; }
    }
    dst[i] = '\0';
}

static Applicant makeApplicant(int id, const char* name, const char* email,
                               const char* edu, double gpa, int exp,
                               const char* skill1, const char* skill2) {
    Applicant a{};
    a.applicantID = id;
    copyText(a.fullName, name, sizeof(a.fullName));
    copyText(a.email, email, sizeof(a.email));
    copyText(a.phone, "0911000000", sizeof(a.phone));
    copyText(a.educationLevel, edu, sizeof(a.educationLevel));
    a.gpa = gpa;
    a.yearsExperience = exp;
    copyText(a.skills[0], skill1, 30);
    copyText(a.skills[1], skill2, 30);
    a.skillCount = (skill2 && skill2[0] != '\0') ? 2 : 1;
    copyText(a.registeredDate, "2026-12-22", sizeof(a.registeredDate));
    a.isActive = true;
    return a;
}

static JobVacancy makeVacancy(int id, const char* title, const char* dept,
                              double minGpa, int minExp, const char* reqSkill,
                              int openings) {
    JobVacancy v{};
    v.vacancyID = id;
    copyText(v.title, title, sizeof(v.title));
    copyText(v.department, dept, sizeof(v.department));
    copyText(v.requiredEducation, "BSc", sizeof(v.requiredEducation));
    v.minGPA = minGpa;
    v.minExperience = minExp;
    copyText(v.requiredSkills[0], reqSkill, 30);
    v.reqSkillCount = 1;
    v.salaryMin = 15000;
    v.salaryMax = 30000;
    v.openingsCount = openings;
    copyText(v.deadline, "2027-01-31", sizeof(v.deadline));
    v.isOpen = true;
    return v;
}

static int exportAllVacancies(VacancyManager& vm, JobVacancy* outArr[], int maxCap) {
    int count = vm.getSize();
    if (count > maxCap) count = maxCap;
    for (int i = 0; i < count; ++i) outArr[i] = vm.getVacancyAt(i);
    return count;
}

static void refreshMatchingGraph(ApplicantRegistry& reg, VacancyManager& vm, MatchingGraph& graph) {
    Applicant* apps[100]{};
    JobVacancy* vacs[100]{};
    int nApps = reg.exportToArray(apps, 100);
    int nVacs = exportAllVacancies(vm, vacs, 100);
    graph.rebuildFromRegistry(apps, nApps, vacs, nVacs);
}

static void addVacancyEverywhere(VacancyManager& vm, DepartmentTree& dept,
                                 VacancyBST& bst, const JobVacancy& v) {
    if (vm.addVacancy(v)) {
        bst.insert(v.vacancyID, vm.findVacancy(v.vacancyID));
        dept.attachVacancyToDept(v.department, v.vacancyID);
    }
}

static void seedSampleData(ApplicantRegistry& reg, VacancyManager& vm,
                           DepartmentTree& dept, VacancyBST& bst,
                           CircularIntakeQueue& intakeQ, UrgentReviewDeque& reviewDq,
                           InterviewWaitingQueue& waitQ, InterviewPriorityQueue& prioQ,
                           CircularRecruiterRing& ring, StatusManager& sm,
                           MatchingGraph& graph, int& nextAppID) {
    reg.registerApplicant(makeApplicant(1001, "Sara Tadesse", "sara@mail.com", "MSc", 3.8, 4, "C++", "DSA"));
    reg.registerApplicant(makeApplicant(1002, "Abebe Kebede", "abebe@mail.com", "BSc", 3.4, 2, "Java", "SQL"));
    reg.registerApplicant(makeApplicant(1003, "Hana Bekele", "hana@mail.com", "PhD", 3.9, 6, "Python", "C++"));
    reg.registerApplicant(makeApplicant(1004, "Dawit Alemu", "dawit@mail.com", "BSc", 3.1, 1, "HTML", "CSS"));
    reg.registerApplicant(makeApplicant(1005, "Meron Tesfaye", "meron@mail.com", "MSc", 3.7, 5, "C++", "SQL"));
    reg.registerApplicant(makeApplicant(1006, "Yonas Girma", "yonas@mail.com", "Diploma", 2.9, 3, "Python", ""));

    dept.addDepartment("TechCorp", "Engineering");
    dept.addDepartment("Engineering", "Software");
    dept.addDepartment("Engineering", "Data");

    addVacancyEverywhere(vm, dept, bst, makeVacancy(2002, "Backend C++ Engineer", "Software", 3.2, 2, "C++", 2));
    addVacancyEverywhere(vm, dept, bst, makeVacancy(2001, "Data Analyst", "Data", 3.0, 1, "Python", 1));
    addVacancyEverywhere(vm, dept, bst, makeVacancy(2003, "Systems Architect", "Software", 3.5, 4, "DSA", 1));

    Recruiter r1{501, "Selam Abebe", "Software", 0};
    Recruiter r2{502, "Bereket Tadesse", "Data", 0};
    Recruiter r3{503, "Lidya Girma", "Software", 0};
    ring.insertEnd(r1);
    ring.insertEnd(r2);
    ring.insertEnd(r3);

    Application apps[4] = {
        {3001, 1001, 2002, STATUS_SUBMITTED, 91.5, 1, 0, "2026-12-22", "2026-12-22"},
        {3002, 1002, 2002, STATUS_SCREENING, 74.0, 3, 0, "2026-12-22", "2026-12-22"},
        {3003, 1003, 2001, STATUS_SHORTLISTED, 95.0, 2, 0, "2026-12-22", "2026-12-22"},
        {3004, 1005, 2003, STATUS_SUBMITTED, 88.0, 2, 0, "2026-12-22", "2026-12-22"}
    };
    for (int i = 0; i < 4; ++i) {
        Recruiter* assigned = ring.assignNextRecruiter();
        if (assigned) apps[i].assignedRecruiterID = assigned->recruiterID;
        sm.addApplicationRecord(apps[i]);
        intakeQ.enqueue(apps[i]);
        if (apps[i].priorityTier == 1) reviewDq.enqueueFront(apps[i]);
        else reviewDq.enqueueRear(apps[i]);
        prioQ.enqueue(apps[i]);
    }
    waitQ.enqueue(apps[2]);
    nextAppID = 3005;
    refreshMatchingGraph(reg, vm, graph);
}

static void handleApplicantMenu(ApplicantRegistry& reg, VacancyManager& vm, MatchingGraph& graph) {
    int ch = -1;
    do {
        cout << "\n--- [Section 1] Applicant Registry (M1) ---\n"
             << "1. Register new applicant\n2. Display all (forward)\n3. Display all (backward)\n"
             << "4. Find applicant by ID (O(1) Hash) & stats\n5. Delete applicant by ID\n0. Back\nChoice: ";
        if (!(cin >> ch)) { clearInput(); continue; }
        if (ch == 1) {
            int id, exp; double gpa; char name[60], email[60], edu[30], skill[30];
            cout << "ID: "; cin >> id; clearInput();
            cout << "Full Name: "; cin.getline(name, 60);
            cout << "Email: "; cin.getline(email, 60);
            cout << "Education (BSc/MSc/PhD/Diploma): "; cin.getline(edu, 30);
            cout << "GPA (0-4): "; cin >> gpa;
            cout << "Years Exp: "; cin >> exp; clearInput();
            cout << "Main Skill: "; cin.getline(skill, 30);
            if (reg.registerApplicant(makeApplicant(id, name, email, edu, gpa, exp, skill, ""))) {
                refreshMatchingGraph(reg, vm, graph);
                cout << "[OK] Applicant registered.\n";
            } else cout << "[FAIL] Registration rejected.\n";
        } else if (ch == 2) reg.displayAllForward();
        else if (ch == 3) reg.displayAllBackward();
        else if (ch == 4) {
            int id; cout << "Applicant ID: "; cin >> id;
            Applicant* a = reg.findByID(id);
            if (a) cout << "[FOUND] " << a->fullName << " | GPA: " << a->gpa << " | " << a->email << "\n";
            else cout << "[NOT FOUND]\n";
            reg.displayIndexStats();
        } else if (ch == 5) {
            int id; cout << "Applicant ID to delete: "; cin >> id;
            if (reg.deleteApplicant(id)) {
                refreshMatchingGraph(reg, vm, graph);
                cout << "[DELETED]\n";
            } else cout << "[NOT FOUND]\n";
        }
    } while (ch != 0);
}

static void handleVacancyMenu(ApplicantRegistry& reg, VacancyManager& vm,
                              DepartmentTree& dept, VacancyBST& bst, MatchingGraph& graph) {
    int ch = -1;
    do {
        cout << "\n--- [Section 2] Vacancy Manager & Trees (M2) ---\n"
             << "1. Add new vacancy\n2. Display all vacancies\n3. Display department tree hierarchy\n"
             << "4. BST Inorder & Level-Order traversals\n5. Search or Delete vacancy in BST\n0. Back\nChoice: ";
        if (!(cin >> ch)) { clearInput(); continue; }
        if (ch == 1) {
            int id, exp, open; double gpa; char title[60], dep[40], skill[30];
            cout << "Vacancy ID: "; cin >> id; clearInput();
            cout << "Title: "; cin.getline(title, 60);
            cout << "Department (Software/Data): "; cin.getline(dep, 40);
            cout << "Min GPA: "; cin >> gpa;
            cout << "Min Exp: "; cin >> exp;
            cout << "Openings: "; cin >> open; clearInput();
            cout << "Required Skill: "; cin.getline(skill, 30);
            addVacancyEverywhere(vm, dept, bst, makeVacancy(id, title, dep, gpa, exp, skill, open));
            refreshMatchingGraph(reg, vm, graph);
            cout << "[OK] Vacancy added.\n";
        } else if (ch == 2) vm.displayVacancies();
        else if (ch == 3) dept.displayHierarchy();
        else if (ch == 4) { bst.traverseInorder(); bst.traverseLevelOrder(); }
        else if (ch == 5) {
            int id, act; cout << "Vacancy ID: "; cin >> id;
            cout << "1=Search, 2=Delete (Copying), 3=Delete (Merging): "; cin >> act;
            if (act == 1) {
                JobVacancy* v = bst.search(id);
                cout << (v ? string("[FOUND] ") + v->title + "\n" : "[NOT FOUND]\n");
            } else if (act == 2 || act == 3) {
                bool ok = bst.remove(id, act == 2 ? DELETE_BY_COPYING : DELETE_BY_MERGING);
                if (ok) { vm.removeVacancy(id); refreshMatchingGraph(reg, vm, graph); }
                cout << (ok ? "[REMOVED]\n" : "[NOT FOUND]\n");
            }
        }
    } while (ch != 0);
}

static void handleApplicationMenu(ApplicantRegistry& reg, VacancyManager& vm, RankingEngine& ranker,
                                  CircularIntakeQueue& intakeQ, UrgentReviewDeque& reviewDq,
                                  InterviewWaitingQueue& waitQ, InterviewPriorityQueue& prioQ,
                                  CircularRecruiterRing& ring, StatusManager& sm, int& nextAppID) {
    int ch = -1;
    do {
        cout << "\n--- [Section 3] Applications, Queues & Recruiter Ring (M3) ---\n"
             << "1. Submit job application (auto-assigns recruiter)\n"
             << "2. Process next priority candidate into Interview Queue\n"
             << "3. Demo Priority Queue Demerge & Merge\n"
             << "4. Display Queues, Deque & Circular Recruiter Ring\n0. Back\nChoice: ";
        if (!(cin >> ch)) { clearInput(); continue; }
        if (ch == 1) {
            int appId, vacId, tier;
            cout << "Applicant ID: "; cin >> appId;
            cout << "Vacancy ID: "; cin >> vacId;
            cout << "Priority Tier (1=Urgent/Referral, 2=Senior, 3=General): "; cin >> tier;
            Applicant* a = reg.findByID(appId);
            JobVacancy* v = vm.findVacancy(vacId);
            if (!a || !v || !v->isOpen) { cout << "[FAIL] Invalid applicant or closed vacancy.\n"; continue; }
            if (sm.hasApplied(appId, vacId)) { cout << "[FAIL] Duplicate application.\n"; continue; }

            Recruiter* rec = ring.assignNextRecruiter();
            Application app{nextAppID++, appId, vacId, STATUS_SUBMITTED,
                            ranker.computeQualificationScore(*a, v), tier,
                            rec ? rec->recruiterID : 0, "2026-12-22", "2026-12-22"};
            intakeQ.enqueue(app);
            if (tier == 1) reviewDq.enqueueFront(app);
            else reviewDq.enqueueRear(app);
            prioQ.enqueue(app);
            sm.addApplicationRecord(app);
            cout << "[OK] Submitted App #" << app.applicationID << " | Score=" << app.matchScore
                 << " | Assigned Recruiter #" << app.assignedRecruiterID << "\n";
        } else if (ch == 2) {
            Application top{};
            if (prioQ.dequeueHighestPriority(top)) {
                waitQ.enqueue(top);
                cout << "[OK] Moved App #" << top.applicationID << " (Tier " << top.priorityTier
                     << ", Score " << top.matchScore << ") to Interview Waiting Queue.\n";
            } else cout << "[EMPTY] Priority queue is empty.\n";
        } else if (ch == 3) {
            InterviewPriorityQueue urgentQ, standardQ;
            prioQ.demergeByTier(urgentQ, standardQ);
            cout << "Demerged -> Urgent=" << urgentQ.getSize() << ", Standard=" << standardQ.getSize() << "\n";
            prioQ.mergeQueues(urgentQ, standardQ);
            cout << "Merged back -> Total=" << prioQ.getSize() << "\n";
            prioQ.display();
        } else if (ch == 4) {
            intakeQ.display();
            reviewDq.display();
            waitQ.display();
            ring.displayForward();
            ring.displayBackward();
        }
    } while (ch != 0);
}

static void handleSearchAndGraphMenu(ApplicantRegistry& reg, VacancyManager& vm,
                                     SearchEngine& se, MatchingGraph& graph) {
    int ch = -1;
    do {
        cout << "\n--- [Section 4] Search Engine & Skill Matching Graph (M4) ---\n"
             << "1. Search applicants by skill (Linear)\n"
             << "2. Search vacancies by department (Linear)\n"
             << "3. Compare Linear vs Binary vs Interpolation Search by ID\n"
             << "4. Graph: BFS Vacancy Recommendations for Applicant\n"
             << "5. Graph: DFS Skill-to-Vacancy Path\n"
             << "6. Graph: Display Adjacency List & Matrix Summary\n0. Back\nChoice: ";
        if (!(cin >> ch)) { clearInput(); continue; }
        if (ch == 1) {
            char skill[30]; Applicant* apps[100]{}; Applicant* res[100]{};
            int n = reg.exportToArray(apps, 100);
            clearInput(); cout << "Skill keyword: "; cin.getline(skill, 30);
            int hits = se.linearSearchApplicantsBySkill(apps, n, skill, res, 100);
            cout << "Found " << hits << " applicant(s):\n";
            for (int i = 0; i < hits; ++i) cout << "  #" << res[i]->applicantID << " " << res[i]->fullName << "\n";
        } else if (ch == 2) {
            char dept[40]; JobVacancy* vacs[100]{}; JobVacancy* res[100]{};
            int n = exportAllVacancies(vm, vacs, 100);
            clearInput(); cout << "Department keyword: "; cin.getline(dept, 40);
            int hits = se.linearSearchVacanciesByDept(vacs, n, dept, res, 100);
            cout << "Found " << hits << " vacancy(ies):\n";
            for (int i = 0; i < hits; ++i) cout << "  #" << res[i]->vacancyID << " " << res[i]->title << "\n";
        } else if (ch == 3) {
            int keyID = 0, cLin = 0, cBin = 0, cInt = 0;
            Applicant* apps[100]{};
            int n = reg.exportToArray(apps, 100);
            cout << "Enter Applicant ID to search (e.g. 1005): "; cin >> keyID;
            quickSortByID(apps, 0, n - 1);
            int idxL = se.linearSearchApplicantByID(apps, n, keyID, cLin);
            int idxB = se.binarySearchApplicantByID(apps, n, keyID, cBin);
            int idxI = se.interpolationSearchByID(apps, n, keyID, cInt);
            cout << "Linear index=" << idxL << " (" << cLin << " comps) | "
                 << "Binary index=" << idxB << " (" << cBin << " comps) | "
                 << "Interpolation index=" << idxI << " (" << cInt << " comps)\n";
        } else if (ch == 4) {
            int appId; cout << "Applicant ID (e.g. 1001): "; cin >> appId;
            graph.bfsRecommendVacanciesForApplicant(appId);
        } else if (ch == 5) {
            int appId, vacId;
            cout << "Applicant ID (e.g. 1001): "; cin >> appId;
            cout << "Vacancy ID (e.g. 2002): "; cin >> vacId;
            graph.dfsFindSkillPath(appId, vacId);
        } else if (ch == 6) {
            graph.displayAdjacencyList();
            graph.displayAdjacencyMatrixSummary();
        }
    } while (ch != 0);
}

static void handleRankingMenu(ApplicantRegistry& reg, VacancyManager& vm, RankingEngine& ranker) {
    int vacId = 0, algo = 7, k = 3;
    cout << "\n--- [Section 5] Qualification Ranking (M5) ---\n"
         << "Vacancy ID (e.g. 2002): ";
    if (!(cin >> vacId)) { clearInput(); return; }
    JobVacancy* vac = vm.findVacancy(vacId);
    if (!vac) { cout << "[NOT FOUND] Vacancy #" << vacId << "\n"; return; }

    cout << "Algorithm (1=Simple,2=Bubble,3=Selection,4=Insertion,5=BinInsert,"
         << "6=Shell,7=Quick,8=MaxHeap,9=MinHeap,10=Merge): ";
    if (!(cin >> algo) || algo < 1 || algo > 10) { clearInput(); algo = 7; }

    Applicant* arr[100]{};
    int n = reg.exportToArray(arr, 100);
    SortMetrics m{};
    ranker.rankForVacancy(arr, n, *vac, algo, m);
    cout << "\nRanked for '" << vac->title << "' (Comparisons=" << m.comparisons << ", Swaps=" << m.swaps << "):\n";
    for (int i = 0; i < n; ++i) {
        cout << (i + 1) << ". " << arr[i]->fullName << " (ID #" << arr[i]->applicantID
             << ") -> Score: " << arr[i]->qualificationScore << "\n";
    }
    cout << "Top-K count via Max-Heap: ";
    if (cin >> k) ranker.displayTopKApplicants(arr, n, k);
    else clearInput();
}

static void handleStatusMenu(StatusManager& sm, ExpressionEvaluator& eval) {
    int ch = -1;
    do {
        cout << "\n--- [Section 6] Status Manager, Undo/Redo & Formula (M6) ---\n"
             << "1. Update application status\n2. Undo last status change\n3. Redo last status change\n"
             << "4. View applications by status\n5. View audit trail (newest first)\n"
             << "6. Evaluate custom scoring formula\n0. Back\nChoice: ";
        if (!(cin >> ch)) { clearInput(); continue; }
        if (ch == 1) {
            int appId, stNum; char reason[80];
            cout << "Application ID (e.g. 3001..3004): "; cin >> appId;
            cout << "New Status (0=SUBMITTED,1=SCREENING,2=SHORTLISTED,3=INTERVIEW,4=OFFERED,5=HIRED,6=REJECTED): ";
            cin >> stNum; clearInput();
            cout << "Reason: "; cin.getline(reason, 80);
            if (stNum >= 0 && stNum <= 7 && sm.updateStatus(appId, static_cast<ApplicationStatus>(stNum), reason))
                cout << "[OK] Status updated.\n";
            else cout << "[FAIL] Could not update status.\n";
        } else if (ch == 2) {
            if (sm.undoLastStatusChange()) cout << "[OK] Undone.\n";
        } else if (ch == 3) {
            if (sm.redoLastStatusChange()) cout << "[OK] Redone.\n";
        } else if (ch == 4) {
            int stNum; cout << "Status code (0..7): "; cin >> stNum;
            if (stNum >= 0 && stNum <= 7) sm.displayApplicationsByStatus(static_cast<ApplicationStatus>(stNum));
        } else if (ch == 5) sm.displayAuditLogBackward();
        else if (ch == 6) {
            char formula[128]; double gpa; int exp, skills;
            clearInput();
            cout << "Formula (e.g. (gpa * 25) + (exp * 10) + (skills * 5)): ";
            cin.getline(formula, 128);
            cout << "Enter gpa, exp, skills: ";
            if (cin >> gpa >> exp >> skills)
                cout << "Score = " << eval.evaluateInfixFormula(formula, gpa, exp, skills) << "\n";
            else clearInput();
        }
    } while (ch != 0);
}

static void handleBenchmarkMenu(ApplicantRegistry& reg, VacancyManager& vm,
                                RankingEngine& ranker, SearchEngine& se) {
    Applicant* base[100]{};
    Applicant* work[100]{};
    int n = reg.exportToArray(base, 100);
    JobVacancy* v = vm.getVacancyAt(0);
    if (n <= 0 || !v) { cout << "Not enough data to benchmark.\n"; return; }

    for (int i = 0; i < n; ++i) base[i]->qualificationScore = ranker.computeQualificationScore(*base[i], v);

    BenchmarkResult rows[9];
    const char* sNames[6] = {"Bubble Sort", "Selection Sort", "Insertion Sort", "Shell Sort", "Quick Sort", "Merge Sort"};
    const char* sBigOs[6] = {"O(n^2)", "O(n^2)", "O(n^2)", "O(n^1.25)", "O(n log n)", "O(n log n)"};

    for (int a = 0; a < 6; ++a) {
        for (int i = 0; i < n; ++i) work[i] = base[i];
        SortMetrics m{}; Benchmark bm;
        bm.startTimer();
        if (a == 0) bubbleSortByScore(work, n, m);
        else if (a == 1) selectionSortByScore(work, n, m);
        else if (a == 2) insertionSortByScore(work, n, m);
        else if (a == 3) shellSortByScore(work, n, m);
        else if (a == 4) quickSortByScore(work, 0, n - 1, m);
        else mergeSortStable(work, 0, n - 1, m);
        rows[a] = {sNames[a], n, m.comparisons, m.swaps, bm.stopTimerMs(), sBigOs[a]};
    }

    quickSortByID(work, 0, n - 1);
    int targetID = work[n - 1]->applicantID;
    int c1 = 0, c2 = 0, c3 = 0;
    Benchmark bm;
    bm.startTimer(); se.linearSearchApplicantByID(work, n, targetID, c1);
    rows[6] = {"Linear Search (ID)", n, c1, 0, bm.stopTimerMs(), "O(n)"};
    bm.startTimer(); se.binarySearchApplicantByID(work, n, targetID, c2);
    rows[7] = {"Binary Search (ID)", n, c2, 0, bm.stopTimerMs(), "O(log n)"};
    bm.startTimer(); se.interpolationSearchByID(work, n, targetID, c3);
    rows[8] = {"Interpolation Search", n, c3, 0, bm.stopTimerMs(), "O(log log n)"};

    Benchmark::printBenchmarkTable(rows, 9);
}

int main() {
    ApplicantRegistry reg;
    VacancyManager vm;
    DepartmentTree dept("TechCorp");
    VacancyBST bst;
    CircularIntakeQueue intakeQ;
    UrgentReviewDeque reviewDq;
    InterviewWaitingQueue waitQ;
    InterviewPriorityQueue prioQ;
    CircularRecruiterRing ring;
    SearchEngine se;
    MatchingGraph graph;
    RankingEngine ranker;
    StatusManager sm;
    ExpressionEvaluator eval;
    int nextAppID = 3001;

    seedSampleData(reg, vm, dept, bst, intakeQ, reviewDq, waitQ, prioQ, ring, sm, graph, nextAppID);

    int choice = -1;
    do {
        cout << "\n=============================================\n"
             << " Job Recruitment & Applicant Management System\n"
             << "=============================================\n"
             << "1. Register & Manage Applicants        (Member 1)\n"
             << "2. Add & Manage Job Vacancies & Trees  (Member 2)\n"
             << "3. Submit Applications & Queues        (Member 3)\n"
             << "4. Search & Matching Graph             (Member 4)\n"
             << "5. Rank Applicants by Qualifications   (Member 5)\n"
             << "6. Manage Application Statuses         (Member 6)\n"
             << "7. Run Search & Sort Benchmark Table   (All)\n"
             << "0. Exit\nChoice: ";
        if (!(cin >> choice)) { clearInput(); continue; }

        if (choice == 1) handleApplicantMenu(reg, vm, graph);
        else if (choice == 2) handleVacancyMenu(reg, vm, dept, bst, graph);
        else if (choice == 3) handleApplicationMenu(reg, vm, ranker, intakeQ, reviewDq, waitQ, prioQ, ring, sm, nextAppID);
        else if (choice == 4) handleSearchAndGraphMenu(reg, vm, se, graph);
        else if (choice == 5) handleRankingMenu(reg, vm, ranker);
        else if (choice == 6) handleStatusMenu(sm, eval);
        else if (choice == 7) handleBenchmarkMenu(reg, vm, ranker, se);
        else if (choice == 0) cout << "Goodbye!\n";
        else cout << "Invalid choice.\n";
    } while (choice != 0);

    return 0;
}

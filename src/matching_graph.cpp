
#include "matching_graph.h"

#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

bool graphStringEqual(const char* a, const char* b) {

    if (!a || !b)
        return false;

    while (*a && *b) {

        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return false;

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

MatchingGraph::MatchingGraph() {

    numVertices = 0;

    for (int i = 0; i < MAX_VERTICES; i++) {

        adjList[i] = nullptr;

        for (int j = 0; j < MAX_VERTICES; j++) {
            adjMatrix[i][j] = 0;
        }
    }
}

void MatchingGraph::clearGraph() {

    for (int i = 0; i < MAX_VERTICES; i++) {

        AdjListNode* current = adjList[i];

        while (current != nullptr) {

            AdjListNode* temp = current;

            current = current->next;

            delete temp;
        }

        adjList[i] = nullptr;
    }

    numVertices = 0;

    for (int i = 0; i < MAX_VERTICES; i++) {

        for (int j = 0; j < MAX_VERTICES; j++) {
            adjMatrix[i][j] = 0;
        }
    }
}

MatchingGraph::~MatchingGraph() {

    clearGraph();
}
int MatchingGraph::findApplicantVertex(
    int applicantID) const {

    for (int i = 0; i < numVertices; i++) {

        if (vertices[i].type == V_APPLICANT &&
            vertices[i].refID == applicantID)
            return i;
    }

    return -1;
}

int MatchingGraph::findVacancyVertex(
    int vacancyID) const {

    for (int i = 0; i < numVertices; i++) {

        if (vertices[i].type == V_VACANCY &&
            vertices[i].refID == vacancyID)
            return i;
    }

    return -1;
}

int MatchingGraph::findSkillVertex(
    const char* skill) const {

    for (int i = 0; i < numVertices; i++) {

        if (vertices[i].type == V_SKILL &&
            graphStringEqual(vertices[i].label, skill))
            return i;
    }

    return -1;
}

int MatchingGraph::addVertex(
    VertexType type,
    const char* label,
    int refID) {

    if (!label || numVertices >= MAX_VERTICES)
        return -1;

    if (type == V_SKILL) {

        int existing = findSkillVertex(label);

        if (existing != -1)
            return existing;
    }
    if (type == V_APPLICANT) {

        int existing = findApplicantVertex(refID);

        if (existing != -1)
            return existing;
    }
    if (type == V_VACANCY) {

        int existing = findVacancyVertex(refID);

        if (existing != -1)
            return existing;
    }

    int index = numVertices;

    vertices[index].id = index;
    vertices[index].type = type;
    vertices[index].refID = refID;

    strncpy(
        vertices[index].label,
        label,
        sizeof(vertices[index].label) - 1
    );

    vertices[index].label[
        sizeof(vertices[index].label) - 1
    ] = '\0';

    adjList[index] = nullptr;

    numVertices++;

    return index;
}
void MatchingGraph::addUndirectedEdge(
    int u, int v, int weight) {

    if (u < 0 || v < 0 ||
        u >= numVertices || v >= numVertices ||
        u == v || weight <= 0)
        return;

    AdjListNode* current = adjList[u];

    while (current != nullptr) {

        if (current->destVertex == v) {

            current->weight = weight;

            adjMatrix[u][v] = weight;
            adjMatrix[v][u] = weight;

            return;
        }

        current = current->next;
    }


    AdjListNode* newNode1 = new AdjListNode;

    newNode1->destVertex = v;
    newNode1->weight = weight;
    newNode1->next = adjList[u];

    adjList[u] = newNode1;


    AdjListNode* newNode2 = new AdjListNode;

    newNode2->destVertex = u;
    newNode2->weight = weight;
    newNode2->next = adjList[v];

    adjList[v] = newNode2;
    adjMatrix[u][v] = weight;
    adjMatrix[v][u] = weight;
}

bool MatchingGraph::hasEdgeMatrix(
    int u, int v) const {

    if (u < 0 || v < 0 ||
        u >= numVertices || v >= numVertices)
        return false;

    return adjMatrix[u][v] != 0;
}
void MatchingGraph::rebuildFromRegistry(
    Applicant* apps[], int nApps,
    JobVacancy* vacs[], int nVacs) {
    clearGraph();

    for (int i = 0; i < nApps; i++) {

        if (!apps || apps[i] == nullptr ||
            !apps[i]->isActive)
            continue;

        char applicantLabel[60];

        snprintf(
            applicantLabel,
            sizeof(applicantLabel),
            "%s",
            apps[i]->fullName
        );

        int applicantVertex = addVertex(
            V_APPLICANT,
            applicantLabel,
            apps[i]->applicantID
        );

        if (applicantVertex == -1)
            continue;

        int skillCount = apps[i]->skillCount;

        if (skillCount > MAX_SKILLS) skillCount = MAX_SKILLS;

        for (int j = 0; j < skillCount; j++) {

            if (apps[i]->skills[j][0] == '\0')
                continue;

            int skillVertex = addVertex(
                V_SKILL,
                apps[i]->skills[j],
                0
            );

            if (skillVertex == -1)
                continue;


            addUndirectedEdge(
                applicantVertex,
                skillVertex,
                1
            );
        }
    }

 

    for (int i = 0; i < nVacs; i++) {

        if (!vacs || vacs[i] == nullptr ||
            !vacs[i]->isOpen ||
            vacs[i]->openingsCount <= 0)
            continue;

        int vacancyVertex = addVertex(
            V_VACANCY,
            vacs[i]->title,
            vacs[i]->vacancyID
        );

        if (vacancyVertex == -1)
            continue;

        int skillCount = vacs[i]->reqSkillCount;

        if (skillCount > MAX_SKILLS) skillCount = MAX_SKILLS;

        for (int j = 0; j < skillCount; j++) {

            if (vacs[i]->requiredSkills[j][0] == '\0')
                continue;

            int skillVertex = addVertex(
                V_SKILL,
                vacs[i]->requiredSkills[j],
                0
            );

            if (skillVertex == -1)
                continue;


            addUndirectedEdge(
                skillVertex,
                vacancyVertex,
                1
            );
        }
    }

    cout << "\nGraph rebuilt successfully!\n";

    cout << "Total vertices: "
         << numVertices << endl;
}


void MatchingGraph::bfsRecommendVacanciesForApplicant(
    int applicantID) {

    int start = findApplicantVertex(applicantID);

    if (start == -1) {

        cout << "\nApplicant not found in graph.\n";

        return;
    }

    bool visited[MAX_VERTICES] = {false};

    int distance[MAX_VERTICES];

    int sharedSkills[MAX_VERTICES] = {0};

    for (int i = 0; i < MAX_VERTICES; i++) {
        distance[i] = -1;
    }

    int q[MAX_VERTICES];
    int qFront = 0, qRear = 0;

    visited[start] = true;
    distance[start] = 0;

    q[qRear++] = start;

    cout << "\nBFS Vacancy Recommendations\n";
    cout << "Applicant: "
         << vertices[start].label << endl;


    while (qFront < qRear) {

        int u = q[qFront++];

        AdjListNode* current = adjList[u];

        while (current != nullptr) {

            int v = current->destVertex;

            if (!visited[v]) {

                visited[v] = true;

                distance[v] = distance[u] + 1;

                if (qRear < MAX_VERTICES) q[qRear++] = v;
            }

            if (distance[u] == 1 &&
                vertices[v].type == V_VACANCY &&
                distance[v] == 2) {

                sharedSkills[v]++;
            }

            current = current->next;
        }
    }

   
    bool found = false;

    for (int i = 0; i < numVertices; i++) {

        if (vertices[i].type == V_VACANCY &&
            distance[i] == 2 &&
            sharedSkills[i] > 0) {

            cout << "\nVacancy: "
                 << vertices[i].label;

            cout << "\nVacancy ID: "
                 << vertices[i].refID;

            cout << "\nShared Skills: "
                 << sharedSkills[i];

            cout << "\n-------------------------";

            found = true;
        }
    }

    if (!found) {

        cout << "\nNo matching vacancies found.\n";
    }
}

void MatchingGraph::dfsFindSkillPath(
    int applicantID, int vacancyID) {

    int start = findApplicantVertex(applicantID);

    int target = findVacancyVertex(vacancyID);

    if (start == -1 || target == -1) {

        cout << "\nApplicant or vacancy not found.\n";

        return;
    }

    bool visited[MAX_VERTICES] = {false};

    int parent[MAX_VERTICES];

    for (int i = 0; i < MAX_VERTICES; i++) {
        parent[i] = -1;
    }

    int st[MAX_VERTICES];
    int top = -1;

    visited[start] = true;

    st[++top] = start;

    bool found = false;

    while (top >= 0) {

        int u = st[top--];

        if (u == target) {

            found = true;

            break;
        }

        AdjListNode* current = adjList[u];

        while (current != nullptr) {

            int v = current->destVertex;

            if (!visited[v]) {

                visited[v] = true;

                parent[v] = u;

                if (top + 1 < MAX_VERTICES) st[++top] = v;
            }

            current = current->next;
        }
    }

    if (!found) {

        cout << "\nPath does not exist.\n";

        return;
    }


    int path[MAX_VERTICES];

    int pathLength = 0;

    int current = target;

    while (current != -1) {

        path[pathLength++] = current;

        current = parent[current];
    }

    cout << "\nDFS Skill-to-Vacancy Path:\n";

    for (int i = pathLength - 1; i >= 0; i--) {

        int v = path[i];

        cout << vertices[v].label;

        if (i > 0)
            cout << " -> ";
    }

    cout << "\n";
}


void MatchingGraph::displayAdjacencyList() const {

    cout << "\n===== ADJACENCY LIST =====\n";

    for (int i = 0; i < numVertices; i++) {

        cout << vertices[i].label << " : ";

        AdjListNode* current = adjList[i];

        while (current != nullptr) {

            cout << vertices[current->destVertex].label
                 << "(" << current->weight << ")";

            if (current->next != nullptr)
                cout << " -> ";

            current = current->next;
        }

        cout << endl;
    }
}


void MatchingGraph::displayAdjacencyMatrixSummary() const {

    int edgeCount = 0;

    for (int i = 0; i < numVertices; i++) {

        for (int j = i + 1; j < numVertices; j++) {

            if (adjMatrix[i][j] != 0)
                edgeCount++;
        }
    }

    cout << "\n===== ADJACENCY MATRIX SUMMARY =====\n";

    cout << "Number of vertices: "
         << numVertices << endl;

    cout << "Number of edges: "
         << edgeCount << endl;

    cout << "Matrix dimensions: "
         << numVertices << " x "
         << numVertices << endl;

    cout << "Memory complexity: O(V^2)\n";

    cout << "Edge checking: O(1)\n";
}


#ifndef MATCHING_GRAPH_H
#define MATCHING_GRAPH_H

#include "models.h"

enum VertexType {
    V_APPLICANT,
    V_SKILL,
    V_VACANCY
};


struct GraphVertex {
    int id;
    VertexType type;
    char label[60];
    int refID;
};

struct AdjListNode {
    int destVertex;
    int weight;
    AdjListNode* next;
};

class MatchingGraph {

private:

    static const int MAX_VERTICES = 150;

    GraphVertex vertices[MAX_VERTICES];

    int numVertices;

    AdjListNode* adjList[MAX_VERTICES];


    int adjMatrix[MAX_VERTICES][MAX_VERTICES];


    int findApplicantVertex(int applicantID) const;
    int findVacancyVertex(int vacancyID) const;
    int findSkillVertex(const char* skill) const;

    void clearGraph();

public:

    MatchingGraph();

    ~MatchingGraph();

    void rebuildFromRegistry(
        Applicant* apps[], int nApps,
        JobVacancy* vacs[], int nVacs
    );

    int addVertex(
        VertexType type,
        const char* label,
        int refID
    );

    void addUndirectedEdge(
        int u, int v, int weight = 1
    );

    bool hasEdgeMatrix(int u, int v) const;

    void bfsRecommendVacanciesForApplicant(
        int applicantID
    );

    void dfsFindSkillPath(
        int applicantID,
        int vacancyID
    );

    void displayAdjacencyList() const;

    void displayAdjacencyMatrixSummary() const;
};

#endif

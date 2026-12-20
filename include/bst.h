
#pragma once

#include "models.h"

enum DeleteStrategy {
    DELETE_BY_COPYING,
    DELETE_BY_MERGING
};

struct BSTNode {
    int key;
    JobVacancy* dataPtr;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int k, JobVacancy* data)
        : key(k), dataPtr(data), left(nullptr), right(nullptr) {}
};

class VacancyBST {
private:
    BSTNode* root;

    void destroyTree(BSTNode* node);

    void preorder(BSTNode* node) const;
    void inorder(BSTNode* node) const;
    void postorder(BSTNode* node) const;

    int getHeight(BSTNode* node) const;
    int getSize(BSTNode* node) const;

    BSTNode* removeCopying(
        BSTNode* node, int key, bool& removed);

    BSTNode* removeMerging(
        BSTNode* node, int key, bool& removed);

public:
    VacancyBST();
    ~VacancyBST();

    // Prevent shallow copying of an owning tree.
    VacancyBST(const VacancyBST&) = delete;
    VacancyBST& operator=(const VacancyBST&) = delete;

    bool insert(int key, JobVacancy* dataPtr);
    JobVacancy* search(int key) const;

    bool remove(
        int key,
        DeleteStrategy strategy = DELETE_BY_COPYING
    );

    void traversePreorder() const;
    void traverseInorder() const;
    void traversePostorder() const;
    void traverseLevelOrder() const;

    int height() const;
    int size() const;
};

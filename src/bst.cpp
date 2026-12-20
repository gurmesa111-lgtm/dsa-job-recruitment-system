
#include "bst.h"
#include <iostream>

using namespace std;

VacancyBST::VacancyBST() : root(nullptr) {}

VacancyBST::~VacancyBST() {
    destroyTree(root);
}

void VacancyBST::destroyTree(BSTNode* node) {
    if (node == nullptr) return;

    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

bool VacancyBST::insert(int key, JobVacancy* dataPtr) {
    if (dataPtr == nullptr || key != dataPtr->vacancyID)
        return false;

    BSTNode** current = &root;

    while (*current != nullptr) {
        if (key == (*current)->key) return false;

        current = (key < (*current)->key)
                    ? &((*current)->left)
                    : &((*current)->right);
    }

    *current = new BSTNode(key, dataPtr);
    return true;
}

JobVacancy* VacancyBST::search(int key) const {
    BSTNode* current = root;

    while (current != nullptr) {
        if (key == current->key) return current->dataPtr;

        current = (key < current->key)
                    ? current->left
                    : current->right;
    }

    return nullptr;
}

BSTNode* VacancyBST::removeCopying(
    BSTNode* node, int key, bool& removed) {

    if (node == nullptr) return nullptr;

    if (key < node->key) {
        node->left = removeCopying(node->left, key, removed);
    } else if (key > node->key) {
        node->right = removeCopying(node->right, key, removed);
    } else {
        removed = true;

        if (!node->left || !node->right) {
            BSTNode* child = node->left ? node->left : node->right;
            delete node;
            return child;
        }

        BSTNode* predecessor = node->left;
        while (predecessor->right)
            predecessor = predecessor->right;

        node->key = predecessor->key;
        node->dataPtr = predecessor->dataPtr;

        bool ignored = false;
        node->left = removeCopying(
            node->left, predecessor->key, ignored);
    }

    return node;
}

BSTNode* VacancyBST::removeMerging(
    BSTNode* node, int key, bool& removed) {

    if (node == nullptr) return nullptr;

    if (key < node->key) {
        node->left = removeMerging(node->left, key, removed);
    } else if (key > node->key) {
        node->right = removeMerging(node->right, key, removed);
    } else {
        removed = true;

        BSTNode* leftSubtree = node->left;
        BSTNode* rightSubtree = node->right;

        if (leftSubtree == nullptr) {
            delete node;
            return rightSubtree;
        }

        if (rightSubtree == nullptr) {
            delete node;
            return leftSubtree;
        }

        BSTNode* predecessor = leftSubtree;

        while (predecessor->right != nullptr)
            predecessor = predecessor->right;

        predecessor->right = rightSubtree;

        delete node;
        return leftSubtree;
    }

    return node;
}

bool VacancyBST::remove(int key, DeleteStrategy strategy) {
    bool removed = false;

    if (strategy == DELETE_BY_MERGING)
        root = removeMerging(root, key, removed);
    else
        root = removeCopying(root, key, removed);

    return removed;
}

void VacancyBST::preorder(BSTNode* node) const {
    if (!node) return;

    cout << node->key << " ";
    preorder(node->left);
    preorder(node->right);
}

void VacancyBST::inorder(BSTNode* node) const {
    if (!node) return;

    inorder(node->left);
    cout << node->key << " ";
    inorder(node->right);
}

void VacancyBST::postorder(BSTNode* node) const {
    if (!node) return;

    postorder(node->left);
    postorder(node->right);
    cout << node->key << " ";
}

void VacancyBST::traversePreorder() const {
    preorder(root);
    cout << '\n';
}

void VacancyBST::traverseInorder() const {
    inorder(root);
    cout << '\n';
}

void VacancyBST::traversePostorder() const {
    postorder(root);
    cout << '\n';
}

void VacancyBST::traverseLevelOrder() const {
    if (!root) {
        cout << '\n';
        return;
    }

    int count = size();
    BSTNode** queue = new BSTNode*[count];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        BSTNode* current = queue[front++];
        cout << current->key << " ";

        if (current->left) queue[rear++] = current->left;
        if (current->right) queue[rear++] = current->right;
    }

    delete[] queue;
    cout << '\n';
}

int VacancyBST::getHeight(BSTNode* node) const {
    if (!node) return 0;

    int leftHeight = getHeight(node->left);
    int rightHeight = getHeight(node->right);

    return 1 + (leftHeight > rightHeight
                ? leftHeight : rightHeight);
}

int VacancyBST::height() const {
    return getHeight(root);
}

int VacancyBST::getSize(BSTNode* node) const {
    if (!node) return 0;

    return 1 + getSize(node->left) + getSize(node->right);
}

int VacancyBST::size() const {
    return getSize(root);
}

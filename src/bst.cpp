
#include "bst.h"

#include <iostream>
using namespace std;

// Constructor
VacancyBST::VacancyBST() : root(nullptr) {}

// Destructor
VacancyBST::~VacancyBST() {
    destroyTree(root);
}

// Recursively release BST nodes.
// JobVacancy objects are owned by the caller.
void VacancyBST::destroyTree(BSTNode* node) {
    if (node == nullptr)
        return;

    destroyTree(node->left);
    destroyTree(node->right);

    delete node;
}

// Insert a vacancy using its ID as the BST key.
bool VacancyBST::insert(int key, JobVacancy* dataPtr) {
    if (dataPtr == nullptr || key != dataPtr->vacancyID)
        return false;

    BSTNode** current = &root;

    while (*current != nullptr) {
        if (key == (*current)->key)
            return false;

        if (key < (*current)->key)
            current = &((*current)->left);
        else
            current = &((*current)->right);
    }

    *current = new BSTNode(key, dataPtr);

    return true;
}

// Search for a vacancy by ID.
JobVacancy* VacancyBST::search(int key) const {
    BSTNode* current = root;

    while (current != nullptr) {
        if (key == current->key)
            return current->dataPtr;

        if (key < current->key)
            current = current->left;
        else
            current = current->right;
    }

    return nullptr;
}

// Remove a node using the deletion-by-copying strategy.
BSTNode* VacancyBST::removeCopying(
    BSTNode* node,
    int key,
    bool& removed
) {
    if (node == nullptr)
        return nullptr;

    if (key < node->key) {
        node->left = removeCopying(node->left, key, removed);
    }
    else if (key > node->key) {
        node->right = removeCopying(node->right, key, removed);
    }
    else {
        removed = true;

        // Case 1: No left child or no right child.
        if (node->left == nullptr || node->right == nullptr) {
            BSTNode* child =
                (node->left != nullptr) ? node->left : node->right;

            delete node;
            return child;
        }

        // Case 2: Two children.
        // Find the inorder predecessor.
        BSTNode* predecessor = node->left;

        while (predecessor->right != nullptr)
            predecessor = predecessor->right;

        // Copy predecessor data into the target node.
        node->key = predecessor->key;
        node->dataPtr = predecessor->dataPtr;

        // Remove the original predecessor node.
        bool ignored = false;

        node->left = removeCopying(
            node->left,
            predecessor->key,
            ignored
        );
    }

    return node;
}

// Remove a node using the deletion-by-merging strategy.
BSTNode* VacancyBST::removeMerging(
    BSTNode* node,
    int key,
    bool& removed
) {
    if (node == nullptr)
        return nullptr;

    if (key < node->key) {
        node->left = removeMerging(node->left, key, removed);
    }
    else if (key > node->key) {
        node->right = removeMerging(node->right, key, removed);
    }
    else {
        removed = true;

        BSTNode* leftSubtree = node->left;
        BSTNode* rightSubtree = node->right;

        // No left subtree.
        if (leftSubtree == nullptr) {
            delete node;
            return rightSubtree;
        }

        // No right subtree.
        if (rightSubtree == nullptr) {
            delete node;
            return leftSubtree;
        }

        // Both subtrees exist.
        // Attach the right subtree to the
        // rightmost node of the left subtree.
        BSTNode* predecessor = leftSubtree;

        while (predecessor->right != nullptr)
            predecessor = predecessor->right;

        predecessor->right = rightSubtree;

        delete node;

        return leftSubtree;
    }

    return node;
}

// Public deletion function.
bool VacancyBST::remove(
    int key,
    DeleteStrategy strategy
) {
    bool removed = false;

    if (strategy == DELETE_BY_COPYING) {
        root = removeCopying(root, key, removed);
    }
    else if (strategy == DELETE_BY_MERGING) {
        root = removeMerging(root, key, removed);
    }
    else {
        return false;
    }

    return removed;
}

// Preorder: Root -> Left -> Right.
void VacancyBST::preorder(BSTNode* node) const {
    if (node == nullptr)
        return;

    cout << node->key << " ";

    preorder(node->left);
    preorder(node->right);
}

// Inorder: Left -> Root -> Right.
void VacancyBST::inorder(BSTNode* node) const {
    if (node == nullptr)
        return;

    inorder(node->left);

    cout << node->key << " ";

    inorder(node->right);
}

// Postorder: Left -> Right -> Root.
void VacancyBST::postorder(BSTNode* node) const {
    if (node == nullptr)
        return;

    postorder(node->left);
    postorder(node->right);

    cout << node->key << " ";
}

// Public traversal functions.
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

// Level-order traversal using a manually implemented array queue.
void VacancyBST::traverseLevelOrder() const {
    if (root == nullptr) {
        cout << '\n';
        return;
    }

    int count = size();

    BSTNode** queue = new BSTNode*[count];

    int front = 0;
    int rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        BSTNode* current = queue[front++];

        cout << current->key << " ";

        if (current->left != nullptr)
            queue[rear++] = current->left;

        if (current->right != nullptr)
            queue[rear++] = current->right;
    }

    delete[] queue;

    cout << '\n';
}

// Calculate the height of a subtree.
int VacancyBST::getHeight(BSTNode* node) const {
    if (node == nullptr)
        return 0;

    int leftHeight = getHeight(node->left);
    int rightHeight = getHeight(node->right);

    return 1 + (
        leftHeight > rightHeight
            ? leftHeight
            : rightHeight
    );
}

// Public height function.
int VacancyBST::height() const {
    return getHeight(root);
}

// Count nodes recursively.
int VacancyBST::getSize(BSTNode* node) const {
    if (node == nullptr)
        return 0;

    return 1
        + getSize(node->left)
        + getSize(node->right);
}

// Public size function.
int VacancyBST::size() const {
    return getSize(root);
}

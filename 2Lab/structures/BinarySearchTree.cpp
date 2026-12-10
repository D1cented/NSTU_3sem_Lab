#include "BinarySearchTree.h"

BinarySearchTree::~BinarySearchTree() {
    destroy(root);
}

void BinarySearchTree::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void BinarySearchTree::clear() {
    destroy(root);
    root = nullptr;
}

bool BinarySearchTree::insert(int value) {
    if (!root) {
        root = new Node(value);
        return true;
    }

    Node* current = root;
    while (true) {
        if (value == current->value) return false;
        Node*& next = value < current->value ? current->left : current->right;
        if (!next) {
            next = new Node(value);
            return true;
        }
        current = next;
    }
}

void BinarySearchTree::collectLeaves(Node* node, std::vector<int>& result) const {
    if (!node) return;
    collectLeaves(node->left, result);
    if (!node->left && !node->right) result.push_back(node->value);
    collectLeaves(node->right, result);
}

std::vector<int> BinarySearchTree::leaves() const {
    std::vector<int> result;
    collectLeaves(root, result);
    return result;
}

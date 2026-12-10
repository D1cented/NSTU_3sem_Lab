#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include <vector>

// Несбалансированное двоичное дерево поиска с уникальными ключами.
class BinarySearchTree {
private:
    struct Node {
        int value;
        Node* left;
        Node* right;
        explicit Node(int key) : value(key), left(nullptr), right(nullptr) {}
    };

    Node* root;

    void destroy(Node* node);
    void collectLeaves(Node* node, std::vector<int>& result) const;

public:
    BinarySearchTree() : root(nullptr) {}
    ~BinarySearchTree();

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    void clear();
    bool insert(int value);
    bool empty() const { return root == nullptr; }
    std::vector<int> leaves() const;
};

#endif

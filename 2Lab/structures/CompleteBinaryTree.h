#ifndef COMPLETE_BINARY_TREE_H
#define COMPLETE_BINARY_TREE_H

#include <iostream>
#include <string>

// Полное бинарное дерево строк из лабораторной работы №1.
// Для задания 5 отдельно реализовано двоичное дерево поиска.
class CompleteBinaryTree {
private:
    struct TNode {
        std::string val;
        TNode* left;
        TNode* right;
        explicit TNode(const std::string& value)
            : val(value), left(nullptr), right(nullptr) {}
    };

    TNode* root;

    void destroy(TNode* node);
    void printInOrder(TNode* node) const;
    void printPreOrder(TNode* node) const;

public:
    CompleteBinaryTree();
    ~CompleteBinaryTree();

    CompleteBinaryTree(const CompleteBinaryTree&) = delete;
    CompleteBinaryTree& operator=(const CompleteBinaryTree&) = delete;

    void clear();
    void insert(const std::string& val);
    bool search(const std::string& val) const;
    bool isComplete() const;
    void printLevelOrder() const;
    void printTraversals() const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif

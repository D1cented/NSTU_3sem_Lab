#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace lr3 {

class CompleteBinaryTree {
public:
    CompleteBinaryTree();
    CompleteBinaryTree(const CompleteBinaryTree& other);
    CompleteBinaryTree(CompleteBinaryTree&& other) noexcept;
    CompleteBinaryTree& operator=(const CompleteBinaryTree& other);
    CompleteBinaryTree& operator=(CompleteBinaryTree&& other) noexcept;
    ~CompleteBinaryTree();

    void insert(const std::string& value);
    bool search(const std::string& value) const;
    bool isComplete() const;

    std::vector<std::string> levelOrder() const;
    std::vector<std::string> inOrder() const;
    std::vector<std::string> preOrder() const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void clear() noexcept;
    void swap(CompleteBinaryTree& other) noexcept;

private:
    struct Node {
        explicit Node(const std::string& value) : value(value) {}
        std::string value;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    static void destroy(Node* node) noexcept;
    static void inOrderNode(const Node* node, std::vector<std::string>& result);
    static void preOrderNode(const Node* node, std::vector<std::string>& result);

    Node* root_;
    std::size_t size_;
};

} // namespace lr3

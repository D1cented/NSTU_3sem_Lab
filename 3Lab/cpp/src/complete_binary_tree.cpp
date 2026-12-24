#include "complete_binary_tree.h"

#include <queue>
#include <utility>

namespace lr3 {

CompleteBinaryTree::CompleteBinaryTree() : root_(nullptr), size_(0) {}

CompleteBinaryTree::CompleteBinaryTree(const CompleteBinaryTree& other)
    : CompleteBinaryTree() {
    for (const auto& value : other.levelOrder()) {
        insert(value);
    }
}

CompleteBinaryTree::CompleteBinaryTree(CompleteBinaryTree&& other) noexcept
    : root_(other.root_), size_(other.size_) {
    other.root_ = nullptr;
    other.size_ = 0;
}

CompleteBinaryTree& CompleteBinaryTree::operator=(const CompleteBinaryTree& other) {
    if (this != &other) {
        CompleteBinaryTree copy(other);
        swap(copy);
    }
    return *this;
}

CompleteBinaryTree& CompleteBinaryTree::operator=(CompleteBinaryTree&& other) noexcept {
    if (this != &other) {
        clear();
        root_ = other.root_;
        size_ = other.size_;
        other.root_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

CompleteBinaryTree::~CompleteBinaryTree() {
    clear();
}

void CompleteBinaryTree::destroy(Node* node) noexcept {
    if (node == nullptr) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void CompleteBinaryTree::insert(const std::string& value) {
    Node* node = new Node(value);
    if (root_ == nullptr) {
        root_ = node;
        size_ = 1;
        return;
    }
    std::queue<Node*> pending;
    pending.push(root_);
    while (!pending.empty()) {
        Node* current = pending.front();
        pending.pop();
        if (current->left == nullptr) {
            current->left = node;
            ++size_;
            return;
        }
        pending.push(current->left);
        if (current->right == nullptr) {
            current->right = node;
            ++size_;
            return;
        }
        pending.push(current->right);
    }
}

bool CompleteBinaryTree::search(const std::string& value) const {
    if (root_ == nullptr) {
        return false;
    }
    std::queue<const Node*> pending;
    pending.push(root_);
    while (!pending.empty()) {
        const Node* current = pending.front();
        pending.pop();
        if (current->value == value) {
            return true;
        }
        if (current->left != nullptr) {
            pending.push(current->left);
        }
        if (current->right != nullptr) {
            pending.push(current->right);
        }
    }
    return false;
}

bool CompleteBinaryTree::isComplete() const {
    if (root_ == nullptr) {
        return true;
    }
    std::queue<const Node*> pending;
    pending.push(root_);
    bool foundGap = false;
    while (!pending.empty()) {
        const Node* current = pending.front();
        pending.pop();
        if (current->left != nullptr) {
            if (foundGap) {
                return false;
            }
            pending.push(current->left);
        } else {
            foundGap = true;
        }
        if (current->right != nullptr) {
            if (foundGap) {
                return false;
            }
            pending.push(current->right);
        } else {
            foundGap = true;
        }
    }
    return true;
}

std::vector<std::string> CompleteBinaryTree::levelOrder() const {
    std::vector<std::string> result;
    result.reserve(size_);
    if (root_ == nullptr) {
        return result;
    }
    std::queue<const Node*> pending;
    pending.push(root_);
    while (!pending.empty()) {
        const Node* current = pending.front();
        pending.pop();
        result.push_back(current->value);
        if (current->left != nullptr) {
            pending.push(current->left);
        }
        if (current->right != nullptr) {
            pending.push(current->right);
        }
    }
    return result;
}

void CompleteBinaryTree::inOrderNode(const Node* node, std::vector<std::string>& result) {
    if (node == nullptr) {
        return;
    }
    inOrderNode(node->left, result);
    result.push_back(node->value);
    inOrderNode(node->right, result);
}

void CompleteBinaryTree::preOrderNode(const Node* node, std::vector<std::string>& result) {
    if (node == nullptr) {
        return;
    }
    result.push_back(node->value);
    preOrderNode(node->left, result);
    preOrderNode(node->right, result);
}

std::vector<std::string> CompleteBinaryTree::inOrder() const {
    std::vector<std::string> result;
    result.reserve(size_);
    inOrderNode(root_, result);
    return result;
}

std::vector<std::string> CompleteBinaryTree::preOrder() const {
    std::vector<std::string> result;
    result.reserve(size_);
    preOrderNode(root_, result);
    return result;
}

std::size_t CompleteBinaryTree::size() const noexcept {
    return size_;
}

bool CompleteBinaryTree::empty() const noexcept {
    return size_ == 0;
}

void CompleteBinaryTree::clear() noexcept {
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
}

void CompleteBinaryTree::swap(CompleteBinaryTree& other) noexcept {
    using std::swap;
    swap(root_, other.root_);
    swap(size_, other.size_);
}

} // namespace lr3

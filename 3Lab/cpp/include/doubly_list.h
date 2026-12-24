#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace lr3 {

class DoublyList {
public:
    DoublyList();
    DoublyList(const DoublyList& other);
    DoublyList(DoublyList&& other) noexcept;
    DoublyList& operator=(const DoublyList& other);
    DoublyList& operator=(DoublyList&& other) noexcept;
    ~DoublyList();

    void pushHead(const std::string& value);
    void pushTail(const std::string& value);
    bool insertAfter(const std::string& target, const std::string& value);
    bool insertBefore(const std::string& target, const std::string& value);

    std::optional<std::string> popHead();
    std::optional<std::string> popTail();
    bool remove(const std::string& value);
    bool removeAfter(const std::string& target);
    bool removeBefore(const std::string& target);

    std::optional<std::string> get(std::size_t index) const;
    int search(const std::string& value) const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void clear() noexcept;
    std::vector<std::string> values() const;
    std::vector<std::string> valuesReverse() const;
    void swap(DoublyList& other) noexcept;

private:
    struct Node {
        explicit Node(const std::string& value) : value(value) {}
        std::string value;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

    void unlink(Node* node);

    Node* head_;
    Node* tail_;
    std::size_t size_;
};

} // namespace lr3

#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace lr3 {

class SinglyList {
public:
    SinglyList();
    SinglyList(const SinglyList& other);
    SinglyList(SinglyList&& other) noexcept;
    SinglyList& operator=(const SinglyList& other);
    SinglyList& operator=(SinglyList&& other) noexcept;
    ~SinglyList();

    void pushHead(const std::string& value);
    void pushTail(const std::string& value);
    bool insertAfter(const std::string& target, const std::string& value);
    bool insertBefore(const std::string& target, const std::string& value);

    std::optional<std::string> popHead();
    std::optional<std::string> popTail();
    bool remove(const std::string& value);
    bool removeAfter(const std::string& target);

    std::optional<std::string> get(std::size_t index) const;
    int search(const std::string& value) const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void clear() noexcept;
    std::vector<std::string> values() const;
    void swap(SinglyList& other) noexcept;

private:
    struct Node {
        explicit Node(const std::string& value) : value(value) {}
        std::string value;
        Node* next = nullptr;
    };

    Node* head_;
    Node* tail_;
    std::size_t size_;
};

} // namespace lr3

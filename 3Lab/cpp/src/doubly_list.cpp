#include "doubly_list.h"

#include <utility>

namespace lr3 {

DoublyList::DoublyList() : head_(nullptr), tail_(nullptr), size_(0) {}

DoublyList::DoublyList(const DoublyList& other) : DoublyList() {
    for (const auto& value : other.values()) {
        pushTail(value);
    }
}

DoublyList::DoublyList(DoublyList&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

DoublyList& DoublyList::operator=(const DoublyList& other) {
    if (this != &other) {
        DoublyList copy(other);
        swap(copy);
    }
    return *this;
}

DoublyList& DoublyList::operator=(DoublyList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

DoublyList::~DoublyList() {
    clear();
}

void DoublyList::unlink(Node* node) {
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        head_ = node->next;
    }
    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        tail_ = node->prev;
    }
    node->prev = nullptr;
    node->next = nullptr;
    --size_;
}

void DoublyList::pushHead(const std::string& value) {
    Node* node = new Node(value);
    node->next = head_;
    if (head_ != nullptr) {
        head_->prev = node;
    } else {
        tail_ = node;
    }
    head_ = node;
    ++size_;
}

void DoublyList::pushTail(const std::string& value) {
    Node* node = new Node(value);
    node->prev = tail_;
    if (tail_ != nullptr) {
        tail_->next = node;
    } else {
        head_ = node;
    }
    tail_ = node;
    ++size_;
}

bool DoublyList::insertAfter(const std::string& target, const std::string& value) {
    Node* current = head_;
    while (current != nullptr && current->value != target) {
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    Node* node = new Node(value);
    node->prev = current;
    node->next = current->next;
    if (current->next != nullptr) {
        current->next->prev = node;
    } else {
        tail_ = node;
    }
    current->next = node;
    ++size_;
    return true;
}

bool DoublyList::insertBefore(const std::string& target, const std::string& value) {
    Node* current = head_;
    while (current != nullptr && current->value != target) {
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    Node* node = new Node(value);
    node->prev = current->prev;
    node->next = current;
    if (current->prev != nullptr) {
        current->prev->next = node;
    } else {
        head_ = node;
    }
    current->prev = node;
    ++size_;
    return true;
}

std::optional<std::string> DoublyList::popHead() {
    if (head_ == nullptr) {
        return std::nullopt;
    }
    Node* old = head_;
    std::string value = old->value;
    unlink(old);
    delete old;
    return value;
}

std::optional<std::string> DoublyList::popTail() {
    if (tail_ == nullptr) {
        return std::nullopt;
    }
    Node* old = tail_;
    std::string value = old->value;
    unlink(old);
    delete old;
    return value;
}

bool DoublyList::remove(const std::string& value) {
    Node* current = head_;
    while (current != nullptr && current->value != value) {
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    unlink(current);
    delete current;
    return true;
}

bool DoublyList::removeAfter(const std::string& target) {
    Node* current = head_;
    while (current != nullptr && current->value != target) {
        current = current->next;
    }
    if (current == nullptr || current->next == nullptr) {
        return false;
    }
    Node* victim = current->next;
    unlink(victim);
    delete victim;
    return true;
}

bool DoublyList::removeBefore(const std::string& target) {
    Node* current = head_;
    while (current != nullptr && current->value != target) {
        current = current->next;
    }
    if (current == nullptr || current->prev == nullptr) {
        return false;
    }
    Node* victim = current->prev;
    unlink(victim);
    delete victim;
    return true;
}

std::optional<std::string> DoublyList::get(std::size_t index) const {
    if (index >= size_) {
        return std::nullopt;
    }
    Node* current = head_;
    for (std::size_t i = 0; i < index; ++i) {
        current = current->next;
    }
    return current->value;
}

int DoublyList::search(const std::string& value) const {
    int index = 0;
    for (Node* current = head_; current != nullptr; current = current->next) {
        if (current->value == value) {
            return index;
        }
        ++index;
    }
    return -1;
}

std::size_t DoublyList::size() const noexcept {
    return size_;
}

bool DoublyList::empty() const noexcept {
    return size_ == 0;
}

void DoublyList::clear() noexcept {
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}

std::vector<std::string> DoublyList::values() const {
    std::vector<std::string> result;
    result.reserve(size_);
    for (Node* current = head_; current != nullptr; current = current->next) {
        result.push_back(current->value);
    }
    return result;
}

std::vector<std::string> DoublyList::valuesReverse() const {
    std::vector<std::string> result;
    result.reserve(size_);
    for (Node* current = tail_; current != nullptr; current = current->prev) {
        result.push_back(current->value);
    }
    return result;
}

void DoublyList::swap(DoublyList& other) noexcept {
    using std::swap;
    swap(head_, other.head_);
    swap(tail_, other.tail_);
    swap(size_, other.size_);
}

} // namespace lr3

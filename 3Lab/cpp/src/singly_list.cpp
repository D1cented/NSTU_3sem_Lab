#include "singly_list.h"

#include <utility>

namespace lr3 {

SinglyList::SinglyList() : head_(nullptr), tail_(nullptr), size_(0) {}

SinglyList::SinglyList(const SinglyList& other) : SinglyList() {
    for (const auto& value : other.values()) {
        pushTail(value);
    }
}

SinglyList::SinglyList(SinglyList&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

SinglyList& SinglyList::operator=(const SinglyList& other) {
    if (this != &other) {
        SinglyList copy(other);
        swap(copy);
    }
    return *this;
}

SinglyList& SinglyList::operator=(SinglyList&& other) noexcept {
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

SinglyList::~SinglyList() {
    clear();
}

void SinglyList::pushHead(const std::string& value) {
    Node* node = new Node(value);
    node->next = head_;
    head_ = node;
    if (tail_ == nullptr) {
        tail_ = node;
    }
    ++size_;
}

void SinglyList::pushTail(const std::string& value) {
    Node* node = new Node(value);
    if (tail_ == nullptr) {
        head_ = node;
        tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    ++size_;
}

bool SinglyList::insertAfter(const std::string& target, const std::string& value) {
    Node* current = head_;
    while (current != nullptr && current->value != target) {
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    Node* node = new Node(value);
    node->next = current->next;
    current->next = node;
    if (current == tail_) {
        tail_ = node;
    }
    ++size_;
    return true;
}

bool SinglyList::insertBefore(const std::string& target, const std::string& value) {
    if (head_ == nullptr) {
        return false;
    }
    if (head_->value == target) {
        pushHead(value);
        return true;
    }
    Node* previous = head_;
    while (previous->next != nullptr && previous->next->value != target) {
        previous = previous->next;
    }
    if (previous->next == nullptr) {
        return false;
    }
    Node* node = new Node(value);
    node->next = previous->next;
    previous->next = node;
    if (node->next == nullptr) {
        tail_ = node;
    }
    ++size_;
    return true;
}

std::optional<std::string> SinglyList::popHead() {
    if (head_ == nullptr) {
        return std::nullopt;
    }
    Node* old = head_;
    std::string value = old->value;
    head_ = old->next;
    if (head_ == nullptr) {
        tail_ = nullptr;
    }
    delete old;
    --size_;
    return value;
}

std::optional<std::string> SinglyList::popTail() {
    if (head_ == nullptr) {
        return std::nullopt;
    }
    if (head_ == tail_) {
        return popHead();
    }
    Node* previous = head_;
    while (previous->next != tail_) {
        previous = previous->next;
    }
    Node* old = tail_;
    std::string value = old->value;
    tail_ = previous;
    previous->next = nullptr;
    delete old;
    --size_;
    return value;
}

bool SinglyList::remove(const std::string& value) {
    if (head_ == nullptr) {
        return false;
    }
    if (head_->value == value) {
        popHead();
        return true;
    }
    Node* previous = head_;
    while (previous->next != nullptr && previous->next->value != value) {
        previous = previous->next;
    }
    if (previous->next == nullptr) {
        return false;
    }
    Node* victim = previous->next;
    previous->next = victim->next;
    if (victim == tail_) {
        tail_ = previous;
    }
    delete victim;
    --size_;
    return true;
}

bool SinglyList::removeAfter(const std::string& target) {
    Node* current = head_;
    while (current != nullptr && current->value != target) {
        current = current->next;
    }
    if (current == nullptr || current->next == nullptr) {
        return false;
    }
    Node* victim = current->next;
    current->next = victim->next;
    if (victim == tail_) {
        tail_ = current;
    }
    delete victim;
    --size_;
    return true;
}

std::optional<std::string> SinglyList::get(std::size_t index) const {
    if (index >= size_) {
        return std::nullopt;
    }
    Node* current = head_;
    for (std::size_t i = 0; i < index; ++i) {
        current = current->next;
    }
    return current->value;
}

int SinglyList::search(const std::string& value) const {
    int index = 0;
    for (Node* current = head_; current != nullptr; current = current->next) {
        if (current->value == value) {
            return index;
        }
        ++index;
    }
    return -1;
}

std::size_t SinglyList::size() const noexcept {
    return size_;
}

bool SinglyList::empty() const noexcept {
    return size_ == 0;
}

void SinglyList::clear() noexcept {
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}

std::vector<std::string> SinglyList::values() const {
    std::vector<std::string> result;
    result.reserve(size_);
    for (Node* current = head_; current != nullptr; current = current->next) {
        result.push_back(current->value);
    }
    return result;
}

void SinglyList::swap(SinglyList& other) noexcept {
    using std::swap;
    swap(head_, other.head_);
    swap(tail_, other.tail_);
    swap(size_, other.size_);
}

} // namespace lr3

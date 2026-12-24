#include "queue.h"

namespace lr3 {

void MyQueue::push(const std::string& value) {
    items_.pushTail(value);
}

std::optional<std::string> MyQueue::pop() {
    return items_.popHead();
}

std::optional<std::string> MyQueue::peek() const {
    return items_.get(0);
}

std::size_t MyQueue::size() const noexcept {
    return items_.size();
}

bool MyQueue::empty() const noexcept {
    return items_.empty();
}

void MyQueue::clear() noexcept {
    items_.clear();
}

std::vector<std::string> MyQueue::values() const {
    return items_.values();
}

} // namespace lr3

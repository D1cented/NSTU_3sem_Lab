#include "stack.h"

namespace lr3 {

void MyStack::push(const std::string& value) {
    items_.pushHead(value);
}

std::optional<std::string> MyStack::pop() {
    return items_.popHead();
}

std::optional<std::string> MyStack::peek() const {
    return items_.get(0);
}

std::size_t MyStack::size() const noexcept {
    return items_.size();
}

bool MyStack::empty() const noexcept {
    return items_.empty();
}

void MyStack::clear() noexcept {
    items_.clear();
}

std::vector<std::string> MyStack::values() const {
    return items_.values();
}

} // namespace lr3

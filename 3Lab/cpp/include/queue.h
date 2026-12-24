#pragma once

#include "doubly_list.h"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace lr3 {

class MyQueue {
public:
    MyQueue() = default;

    void push(const std::string& value);
    std::optional<std::string> pop();
    std::optional<std::string> peek() const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void clear() noexcept;
    std::vector<std::string> values() const;

private:
    DoublyList items_;
};

} // namespace lr3

#pragma once

#include "singly_list.h"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace lr3 {

class MyStack {
public:
    MyStack() = default;

    void push(const std::string& value);
    std::optional<std::string> pop();
    std::optional<std::string> peek() const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void clear() noexcept;
    std::vector<std::string> values() const;

private:
    SinglyList items_;
};

} // namespace lr3

#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace lr3 {

class MyArray {
public:
    MyArray();
    explicit MyArray(std::size_t capacity);
    MyArray(const MyArray& other);
    MyArray(MyArray&& other) noexcept;
    MyArray& operator=(const MyArray& other);
    MyArray& operator=(MyArray&& other) noexcept;
    ~MyArray();

    void pushBack(const std::string& value);
    bool insert(std::size_t index, const std::string& value);
    std::optional<std::string> get(std::size_t index) const;
    bool remove(std::size_t index);
    bool replace(std::size_t index, const std::string& value);

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void clear() noexcept;
    std::vector<std::string> values() const;
    void swap(MyArray& other) noexcept;

private:
    void reserve(std::size_t newCapacity);

    std::string* data_;
    std::size_t size_;
    std::size_t capacity_;
};

} // namespace lr3

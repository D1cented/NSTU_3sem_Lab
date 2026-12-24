#include "array.h"

#include <utility>

namespace lr3 {

MyArray::MyArray() : MyArray(4) {}

MyArray::MyArray(std::size_t capacity)
    : data_(new std::string[capacity == 0 ? 1 : capacity]),
      size_(0),
      capacity_(capacity == 0 ? 1 : capacity) {}

MyArray::MyArray(const MyArray& other)
    : MyArray(other.capacity_ == 0 ? 4 : other.capacity_) {
    for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }
    size_ = other.size_;
}

MyArray::MyArray(MyArray&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

MyArray& MyArray::operator=(const MyArray& other) {
    if (this != &other) {
        MyArray copy(other);
        swap(copy);
    }
    return *this;
}

MyArray& MyArray::operator=(MyArray&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

MyArray::~MyArray() {
    delete[] data_;
}

void MyArray::reserve(std::size_t newCapacity) {
    if (newCapacity <= capacity_) {
        return;
    }
    if (newCapacity == 0) {
        newCapacity = 1;
    }
    std::string* newData = new std::string[newCapacity];
    for (std::size_t i = 0; i < size_; ++i) {
        newData[i] = data_[i];
    }
    delete[] data_;
    data_ = newData;
    capacity_ = newCapacity;
}

void MyArray::pushBack(const std::string& value) {
    if (capacity_ == 0 || size_ == capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_++] = value;
}

bool MyArray::insert(std::size_t index, const std::string& value) {
    if (index > size_) {
        return false;
    }
    if (capacity_ == 0 || size_ == capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    for (std::size_t i = size_; i > index; --i) {
        data_[i] = data_[i - 1];
    }
    data_[index] = value;
    ++size_;
    return true;
}

std::optional<std::string> MyArray::get(std::size_t index) const {
    if (index >= size_) {
        return std::nullopt;
    }
    return data_[index];
}

bool MyArray::remove(std::size_t index) {
    if (index >= size_) {
        return false;
    }
    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
    data_[size_].clear();
    return true;
}

bool MyArray::replace(std::size_t index, const std::string& value) {
    if (index >= size_) {
        return false;
    }
    data_[index] = value;
    return true;
}

std::size_t MyArray::size() const noexcept {
    return size_;
}

bool MyArray::empty() const noexcept {
    return size_ == 0;
}

void MyArray::clear() noexcept {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i].clear();
    }
    size_ = 0;
}

std::vector<std::string> MyArray::values() const {
    std::vector<std::string> result;
    result.reserve(size_);
    for (std::size_t i = 0; i < size_; ++i) {
        result.push_back(data_[i]);
    }
    return result;
}

void MyArray::swap(MyArray& other) noexcept {
    using std::swap;
    swap(data_, other.data_);
    swap(size_, other.size_);
    swap(capacity_, other.capacity_);
}

} // namespace lr3

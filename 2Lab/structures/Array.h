#ifndef ARRAY_H
#define ARRAY_H

#include <cstddef>
#include <iostream>
#include <string>

// Динамический массив строк из лабораторной работы №1.
class MyArray {
private:
    std::string* data;
    std::size_t capacity;
    std::size_t length;

    void resize(std::size_t newCapacity);

public:
    MyArray();
    ~MyArray();

    MyArray(const MyArray&) = delete;
    MyArray& operator=(const MyArray&) = delete;
    MyArray(MyArray&& other) noexcept;
    MyArray& operator=(MyArray&& other) noexcept;

    void push_back(const std::string& value);
    bool insert(std::size_t index, const std::string& value);
    std::string get(std::size_t index) const;
    bool remove(std::size_t index);
    bool replace(std::size_t index, const std::string& value);
    std::size_t size() const;
    void print() const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif

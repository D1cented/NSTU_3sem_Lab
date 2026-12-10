#ifndef SINGLY_LIST_H
#define SINGLY_LIST_H

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

// Односвязный список строк из лабораторной работы №1.
class SinglyList {
private:
    struct SNode {
        std::string val;
        SNode* next;
        explicit SNode(const std::string& value) : val(value), next(nullptr) {}
    };

    SNode* head;
    SNode* tail;

public:
    SinglyList();
    ~SinglyList();

    SinglyList(const SinglyList&) = delete;
    SinglyList& operator=(const SinglyList&) = delete;

    void clear();
    void push_head(const std::string& val);
    void push_tail(const std::string& val);
    bool insert_after(const std::string& target, const std::string& val);
    bool insert_before(const std::string& target, const std::string& val);
    bool pop_head();
    bool pop_tail();
    bool delete_after(const std::string& target);
    bool delete_before(const std::string& target);
    bool delete_value(const std::string& val);
    std::string get(std::size_t index) const;
    int search(const std::string& val) const;
    std::vector<std::string> values() const;
    void print() const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif

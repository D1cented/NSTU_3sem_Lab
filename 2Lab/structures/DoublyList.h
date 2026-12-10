#ifndef DOUBLY_LIST_H
#define DOUBLY_LIST_H

#include <cstddef>
#include <iostream>
#include <string>

// Двусвязный список строк из лабораторной работы №1.
class DoublyList {
public:
    struct DNode {
        std::string val;
        DNode* prev;
        DNode* next;
        explicit DNode(const std::string& value)
            : val(value), prev(nullptr), next(nullptr) {}
    };

private:
    DNode* head;
    DNode* tail;

public:
    DoublyList();
    ~DoublyList();

    DoublyList(const DoublyList&) = delete;
    DoublyList& operator=(const DoublyList&) = delete;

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
    void print() const;
    void print_reverse() const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    // Операции по указателю нужны LRU-кэшу и выполняются за O(1).
    DNode* headNode() const { return head; }
    DNode* tailNode() const { return tail; }
    DNode* pushHeadNode(const std::string& val);
    void removeNode(DNode* node);
    void moveToFront(DNode* node);
};

#endif

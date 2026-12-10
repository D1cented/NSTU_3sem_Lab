#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>

// Очередь строк на односвязном списке.
class MyQueue {
private:
    struct Node {
        std::string val;
        Node* next;
        explicit Node(const std::string& value) : val(value), next(nullptr) {}
    };

    Node* head;
    Node* tail;

public:
    MyQueue();
    ~MyQueue();

    MyQueue(const MyQueue&) = delete;
    MyQueue& operator=(const MyQueue&) = delete;

    void clear();
    void push(const std::string& val);
    bool pop();
    std::string peek() const;
    bool empty() const;
    void print() const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif

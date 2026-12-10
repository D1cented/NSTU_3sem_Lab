#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>

// Стек строк на односвязном списке.
class MyStack {
private:
    struct Node {
        std::string val;
        Node* next;
        Node(const std::string& value, Node* nextNode)
            : val(value), next(nextNode) {}
    };

    Node* topNode;

public:
    MyStack();
    ~MyStack();

    MyStack(const MyStack&) = delete;
    MyStack& operator=(const MyStack&) = delete;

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

#pragma once

#include "array.h"
#include "complete_binary_tree.h"
#include "doubly_list.h"
#include "hash_table.h"
#include "queue.h"
#include "singly_list.h"
#include "stack.h"

#include <string>

namespace lr3 {

class Database {
public:
    Database() = default;

    void fillDemo();
    void saveBinary(const std::string& path) const;
    void loadBinary(const std::string& path);

    MyArray& array() noexcept { return array_; }
    const MyArray& array() const noexcept { return array_; }
    SinglyList& singlyList() noexcept { return singlyList_; }
    const SinglyList& singlyList() const noexcept { return singlyList_; }
    DoublyList& doublyList() noexcept { return doublyList_; }
    const DoublyList& doublyList() const noexcept { return doublyList_; }
    MyStack& stack() noexcept { return stack_; }
    const MyStack& stack() const noexcept { return stack_; }
    MyQueue& queue() noexcept { return queue_; }
    const MyQueue& queue() const noexcept { return queue_; }
    HashTable& hashTable() noexcept { return hashTable_; }
    const HashTable& hashTable() const noexcept { return hashTable_; }
    CompleteBinaryTree& tree() noexcept { return tree_; }
    const CompleteBinaryTree& tree() const noexcept { return tree_; }

private:
    MyArray array_;
    SinglyList singlyList_;
    DoublyList doublyList_;
    MyStack stack_;
    MyQueue queue_;
    HashTable hashTable_;
    CompleteBinaryTree tree_;
};

} // namespace lr3

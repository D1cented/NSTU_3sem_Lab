#define CATCH_CONFIG_ENABLE_BENCHMARKING
#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"

#include "array.h"
#include "complete_binary_tree.h"
#include "doubly_list.h"
#include "hash_table.h"
#include "queue.h"
#include "singly_list.h"
#include "stack.h"

#include <string>

TEST_CASE("C++ structure benchmarks") {
    BENCHMARK("MyArray pushBack") {
        lr3::MyArray values;
        for (int i = 0; i < 1000; ++i) {
            values.pushBack(std::to_string(i));
        }
    };

    BENCHMARK("SinglyList pushTail") {
        lr3::SinglyList values;
        for (int i = 0; i < 1000; ++i) {
            values.pushTail(std::to_string(i));
        }
    };

    BENCHMARK("DoublyList pushTail") {
        lr3::DoublyList values;
        for (int i = 0; i < 1000; ++i) {
            values.pushTail(std::to_string(i));
        }
    };

    BENCHMARK("HashTable insert") {
        lr3::HashTable values;
        for (int i = 0; i < 1000; ++i) {
            values.insert("key" + std::to_string(i), std::to_string(i));
        }
    };

    BENCHMARK("CompleteBinaryTree insert") {
        lr3::CompleteBinaryTree values;
        for (int i = 0; i < 1000; ++i) {
            values.insert(std::to_string(i));
        }
    };

    BENCHMARK("Stack push and pop") {
        lr3::MyStack values;
        for (int i = 0; i < 1000; ++i) {
            values.push(std::to_string(i));
        }
        while (!values.empty()) {
            values.pop();
        }
    };

    BENCHMARK("Queue push and pop") {
        lr3::MyQueue values;
        for (int i = 0; i < 1000; ++i) {
            values.push(std::to_string(i));
        }
        while (!values.empty()) {
            values.pop();
        }
    };
}

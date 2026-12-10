#include "Array.h"
#include "BinarySearchTree.h"
#include "CompleteBinaryTree.h"
#include "DoublyList.h"
#include "HashTable.h"
#include "LruCache.h"
#include "Queue.h"
#include "SinglyList.h"
#include "Stack.h"
#include "StringSet.h"
#include "tasks.h"

#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

int checks = 0;
int failures = 0;

void check(bool condition, const std::string& name) {
    ++checks;
    if (!condition) {
        ++failures;
        std::cerr << "[FAIL] " << name << '\n';
    }
}

using StreamTask = int (*)(std::istream&, std::ostream&);

std::string run(StreamTask task, const std::string& input, int expectedStatus = 0) {
    std::istringstream in(input);
    std::ostringstream out;
    int status = task(in, out);
    check(status == expectedStatus, "код возврата для входа: " + input);
    return out.str();
}

void testBaseStructures() {
    MyArray array;
    array.push_back("a");
    array.push_back("c");
    check(array.insert(1, "b") && array.get(1) == "b", "Array::insert");
    check(array.replace(2, "d") && array.get(2) == "d", "Array::replace");
    check(array.remove(0) && array.size() == 2 && array.get(0) == "b", "Array::remove");
    MyArray moved = std::move(array);
    check(moved.size() == 2 && moved.get(1) == "d", "Array move");

    SinglyList singly;
    singly.push_tail("b");
    singly.push_head("a");
    singly.push_tail("c");
    check(singly.search("b") == 1, "SinglyList::search");
    check(singly.delete_value("b") && singly.values().size() == 2, "SinglyList::delete_value");

    DoublyList doubly;
    doubly.push_tail("a");
    doubly.push_tail("b");
    DoublyList::DNode* tail = doubly.tailNode();
    doubly.moveToFront(tail);
    check(doubly.get(0) == "b" && doubly.get(1) == "a", "DoublyList::moveToFront");
    doubly.removeNode(tail);
    check(doubly.get(0) == "a", "DoublyList::removeNode");

    MyStack stack;
    stack.push("1");
    stack.push("2");
    check(stack.peek() == "2" && stack.pop() && stack.peek() == "1", "Stack LIFO");

    MyQueue queue;
    queue.push("1");
    queue.push("2");
    check(queue.peek() == "1" && queue.pop() && queue.peek() == "2", "Queue FIFO");

    CompleteBinaryTree tree;
    tree.insert("root");
    tree.insert("left");
    tree.insert("right");
    check(tree.search("left") && !tree.search("none") && tree.isComplete(), "CompleteBinaryTree");
}

void testStringSet() {
    StringSet set;
    for (int i = 0; i < 100; ++i) check(set.add(std::to_string(i)), "StringSet unique add");
    check(set.size() == 100 && set.bucketsSize() >= 128, "StringSet rehash");
    check(!set.add("50") && set.contains("99"), "StringSet duplicate and contains");
    check(set.remove("50") && !set.remove("50") && !set.contains("50"), "StringSet remove");

    const std::string filename = "data/unit_set.tmp";
    check(set.add("two words"), "StringSet value with space");
    check(set.saveToFile(filename), "StringSet save");
    StringSet loaded;
    check(loaded.loadFromFile(filename) && loaded.size() == set.size(), "StringSet load");
    check(loaded.contains("two words") && loaded.contains("0"), "StringSet persistence");
    std::remove(filename.c_str());
}

void testTasks() {
    check(run(runTask1, "3 2\nA B C\nA B\nB C\n") == "Возможно\n", "Task 1 possible");
    check(run(runTask1, "4 4\nA B C D\nA B\nA D\nB C\nC A\n") == "Невозможно\n",
          "Task 1 cycle");
    check(run(runTask1, "0 0\n") == "Возможно\n", "Task 1 empty graph");

    check(run(runTask2Batch,
              "5\nSETADD cat\nSETADD cat\nSET_AT cat\nSETDEL cat\nSET_AT cat\n") ==
              "TRUE\nFALSE\n", "Task 2 batch");

    check(run(runTask3, "1 2 3 4\n3 4 5\n") ==
              "Объединение: {1 2 3 4 5}\nПересечение: {3 4}\nРазность A\\B: {1 2}\n",
          "Task 3 operations");
    check(run(runTask3, "\n1 2\n") ==
              "Объединение: {1 2}\nПересечение: {}\nРазность A\\B: {}\n",
          "Task 3 empty set");

    check(run(runTask4, "meow@stud.nstu.ru\n*@stud.nstu.ru\n") == "YES\n", "Task 4 email");
    check(run(runTask4, "hello\nh?lo\n") == "NO\n", "Task 4 question mark");
    check(run(runTask4, "sobaka\ns*ak?\n") == "YES\n", "Task 4 star");
    check(run(runTask4, "\n*\n") == "YES\n", "Task 4 empty text");
    check(run(runTask4, "abc\na*d\n") == "NO\n", "Task 4 mismatch");

    check(run(runTask5, "7 3 2 1 9 5 4 6 8 0\n") == "1 4 6 8\n", "Task 5 sample");
    check(run(runTask5, "5 5 5 0\n") == "5\n", "Task 5 duplicates");
    check(run(runTask5, "0\n") == "\n", "Task 5 empty tree");

    check(run(runTask62, "fall\nredd\n") == "YES\n", "Task 6.2 fall/redd");
    check(run(runTask62, "mad\nodd\n") == "NO\n", "Task 6.2 mad/odd");
    check(run(runTask62, "dad\nada\n") == "YES\n", "Task 6.2 dad/ada");
    check(run(runTask62, "ab\naa\n") == "NO\n", "Task 6.2 reverse mapping");
    check(run(runTask62, "\n\n") == "YES\n", "Task 6.2 empty strings");

    check(run(runTask7,
              "2 8\nSET 1 2\nSET 2 3\nSET 1 5\nSET 4 5\nSET 6 7\nGET 4\nSET 1 2\nGET 3\n") ==
              "5 -1\n", "Task 7 assignment sample");
    check(run(runTask7, "2 5\nSET 1 10\nSET 2 20\nGET 1\nSET 3 30\nGET 2\n") ==
              "10 -1\n", "Task 7 recent access");
    check(run(runTask7, "0 2\nSET 1 10\nGET 1\n") == "-1\n", "Task 7 zero capacity");
}

void testHashTables() {
    HashTable linear(5, ProbingMethod::Linear);
    check(linear.capacity() == 5, "HashTable prime capacity");
    check(linear.put(1, 10) && linear.put(6, 60) && linear.put(11, 110),
          "Linear collisions");
    long long value = 0;
    check(linear.get(6, value) && value == 60, "Linear lookup");
    check(linear.put(6, 66) && linear.get(6, value) && value == 66 && linear.size() == 3,
          "HashTable update");
    check(linear.put(16, 160) && linear.put(21, 210) && !linear.put(26, 260),
          "HashTable full");

    HashTable doubleHash(101, ProbingMethod::DoubleHashing);
    for (int i = 0; i < 100; ++i) check(doubleHash.put(i, i * 3), "Double hashing insert");
    for (int i = 0; i < 100; ++i) {
        check(doubleHash.get(i, value) && value == i * 3, "Double hashing lookup");
    }

    HashTable linearCluster(101, ProbingMethod::Linear);
    HashTable doubleCluster(101, ProbingMethod::DoubleHashing);
    std::size_t linearProbes = 0, doubleProbes = 0;
    for (int i = 0; i < 40; ++i) {
        long long key = static_cast<long long>(i) * 101;
        linearCluster.put(key, key);
        linearProbes += linearCluster.probes();
        doubleCluster.put(key, key);
        doubleProbes += doubleCluster.probes();
    }
    check(linearProbes > doubleProbes, "Double hashing reduces primary clustering");
}

} // namespace

int main() {
    testBaseStructures();
    testStringSet();
    testTasks();
    testHashTables();

    if (failures) {
        std::cerr << failures << " из " << checks << " проверок не пройдено\n";
        return 1;
    }
    std::cout << "Все " << checks << " проверок пройдены\n";
    return 0;
}

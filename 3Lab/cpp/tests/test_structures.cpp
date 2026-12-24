#include "catch2/catch.hpp"

#include "array.h"
#include "complete_binary_tree.h"
#include "doubly_list.h"
#include "hash_table.h"
#include "queue.h"
#include "singly_list.h"
#include "stack.h"

#include <string>
#include <utility>
#include <vector>

using lr3::CompleteBinaryTree;
using lr3::DoublyList;
using lr3::HashTable;
using lr3::MyArray;
using lr3::MyQueue;
using lr3::MyStack;
using lr3::SinglyList;
using Strings = std::vector<std::string>;

namespace {

void checkValue(const std::optional<std::string>& actual, const std::string& expected) {
    REQUIRE(actual.has_value());
    REQUIRE(*actual == expected);
}

} // namespace

TEST_CASE("MyArray supports editing, copying and moving") {
    MyArray array;
    REQUIRE(array.empty());
    REQUIRE_FALSE(array.get(0).has_value());
    REQUIRE_FALSE(array.remove(0));
    REQUIRE_FALSE(array.replace(0, "x"));

    for (int i = 0; i < 5; ++i) {
        array.pushBack("v" + std::to_string(i));
    }
    const Strings initial = {"v0", "v1", "v2", "v3", "v4"};
    REQUIRE(array.values() == initial);
    REQUIRE(array.size() == 5);

    REQUIRE(array.insert(0, "start"));
    REQUIRE(array.insert(3, "middle"));
    REQUIRE(array.insert(array.size(), "end"));
    REQUIRE_FALSE(array.insert(array.size() + 2, "bad"));
    REQUIRE(array.replace(1, "changed"));
    REQUIRE_FALSE(array.replace(100, "bad"));
    checkValue(array.get(1), "changed");
    REQUIRE_FALSE(array.get(100).has_value());

    REQUIRE(array.remove(1));
    REQUIRE_FALSE(array.remove(100));

    MyArray copy(array);
    REQUIRE(copy.values() == array.values());
    MyArray assigned;
    assigned = array;
    REQUIRE(assigned.values() == array.values());

    MyArray moved(std::move(copy));
    REQUIRE(moved.values() == array.values());
    REQUIRE(copy.empty());
    copy.pushBack("after move");
    REQUIRE(copy.size() == 1);

    MyArray moveAssigned;
    moveAssigned = std::move(moved);
    REQUIRE(moveAssigned.values() == array.values());
    REQUIRE(moved.empty());

    array.clear();
    REQUIRE(array.empty());
    REQUIRE(array.values().empty());

    MyArray zeroCapacity(0);
    zeroCapacity.pushBack("works");
    checkValue(zeroCapacity.get(0), "works");
}

TEST_CASE("SinglyList keeps links correct during edits") {
    SinglyList list;
    REQUIRE(list.empty());
    REQUIRE_FALSE(list.popHead().has_value());
    REQUIRE_FALSE(list.popTail().has_value());
    REQUIRE_FALSE(list.insertAfter("x", "y"));
    REQUIRE_FALSE(list.insertBefore("x", "y"));

    list.pushTail("b");
    list.pushHead("a");
    list.pushTail("d");
    REQUIRE(list.insertBefore("a", "start"));
    REQUIRE(list.insertAfter("d", "end"));
    REQUIRE(list.insertBefore("d", "c"));
    REQUIRE_FALSE(list.insertAfter("missing", "x"));
    REQUIRE_FALSE(list.insertBefore("missing", "x"));

    const Strings expected = {"start", "a", "b", "c", "d", "end"};
    REQUIRE(list.values() == expected);
    REQUIRE(list.size() == expected.size());
    checkValue(list.get(2), "b");
    REQUIRE_FALSE(list.get(100).has_value());
    REQUIRE(list.search("c") == 3);
    REQUIRE(list.search("missing") == -1);

    REQUIRE(list.removeAfter("a"));
    REQUIRE_FALSE(list.removeAfter("end"));
    REQUIRE_FALSE(list.removeAfter("missing"));
    REQUIRE(list.remove("start"));
    REQUIRE(list.remove("end"));
    REQUIRE(list.remove("c"));
    REQUIRE_FALSE(list.remove("missing"));
    const Strings remaining = {"a", "d"};
    REQUIRE(list.values() == remaining);

    checkValue(list.popTail(), "d");
    checkValue(list.popHead(), "a");
    REQUIRE(list.empty());
    list.pushTail("single");
    checkValue(list.popTail(), "single");
    REQUIRE(list.empty());

    SinglyList original;
    original.pushTail("one");
    original.pushTail("two");
    SinglyList copy(original);
    REQUIRE(copy.values() == original.values());
    SinglyList assigned;
    assigned = original;
    REQUIRE(assigned.values() == original.values());
    SinglyList moved(std::move(copy));
    REQUIRE(moved.values() == original.values());
    SinglyList moveAssigned;
    moveAssigned = std::move(moved);
    REQUIRE(moveAssigned.values() == original.values());
    original.clear();
    REQUIRE(original.empty());
}

TEST_CASE("DoublyList supports forward and backward edits") {
    DoublyList list;
    REQUIRE_FALSE(list.popHead().has_value());
    REQUIRE_FALSE(list.popTail().has_value());
    REQUIRE_FALSE(list.removeBefore("x"));

    list.pushTail("b");
    list.pushHead("a");
    list.pushTail("d");
    REQUIRE(list.insertBefore("a", "start"));
    REQUIRE(list.insertAfter("d", "end"));
    REQUIRE(list.insertBefore("d", "c"));
    REQUIRE(list.insertAfter("b", "bb"));
    REQUIRE_FALSE(list.insertAfter("missing", "x"));
    REQUIRE_FALSE(list.insertBefore("missing", "x"));

    const Strings expected = {"start", "a", "b", "bb", "c", "d", "end"};
    REQUIRE(list.values() == expected);
    const Strings reversed = {"end", "d", "c", "bb", "b", "a", "start"};
    REQUIRE(list.valuesReverse() == reversed);
    checkValue(list.get(3), "bb");
    REQUIRE(list.search("c") == 4);
    REQUIRE(list.search("missing") == -1);

    REQUIRE(list.removeAfter("a"));
    REQUIRE(list.removeBefore("c"));
    REQUIRE(list.remove("start"));
    REQUIRE(list.remove("end"));
    REQUIRE_FALSE(list.removeAfter("end"));
    REQUIRE_FALSE(list.removeBefore("start"));
    REQUIRE_FALSE(list.remove("missing"));
    const Strings remaining = {"a", "c", "d"};
    REQUIRE(list.values() == remaining);
    REQUIRE(list.valuesReverse() == Strings({"d", "c", "a"}));

    checkValue(list.popHead(), "a");
    checkValue(list.popTail(), "d");
    checkValue(list.popHead(), "c");
    REQUIRE(list.empty());

    DoublyList original;
    original.pushTail("one");
    original.pushTail("two");
    DoublyList copy(original);
    REQUIRE(copy.valuesReverse() == Strings({"two", "one"}));
    DoublyList assigned;
    assigned = original;
    REQUIRE(assigned.values() == original.values());
    DoublyList moved(std::move(copy));
    REQUIRE(moved.values() == original.values());
    DoublyList moveAssigned;
    moveAssigned = std::move(moved);
    REQUIRE(moveAssigned.values() == original.values());
    original.clear();
    REQUIRE(original.empty());
}

TEST_CASE("Stack and queue use their own order") {
    MyStack stack;
    REQUIRE(stack.empty());
    REQUIRE_FALSE(stack.peek().has_value());
    REQUIRE_FALSE(stack.pop().has_value());
    stack.push("bottom");
    stack.push("middle");
    stack.push("top");
    REQUIRE(stack.values() == Strings({"top", "middle", "bottom"}));
    checkValue(stack.peek(), "top");
    MyStack stackCopy(stack);
    REQUIRE(stackCopy.values() == stack.values());
    checkValue(stack.pop(), "top");
    checkValue(stack.pop(), "middle");
    checkValue(stack.pop(), "bottom");
    REQUIRE(stack.empty());
    stack.push("new");
    stack.clear();
    REQUIRE(stack.empty());

    MyQueue queue;
    REQUIRE(queue.empty());
    REQUIRE_FALSE(queue.peek().has_value());
    REQUIRE_FALSE(queue.pop().has_value());
    queue.push("first");
    queue.push("second");
    queue.push("third");
    REQUIRE(queue.values() == Strings({"first", "second", "third"}));
    checkValue(queue.peek(), "first");
    MyQueue queueCopy(queue);
    REQUIRE(queueCopy.values() == queue.values());
    checkValue(queue.pop(), "first");
    checkValue(queue.pop(), "second");
    checkValue(queue.pop(), "third");
    REQUIRE(queue.empty());
    queue.push("new");
    queue.clear();
    REQUIRE(queue.empty());
}

TEST_CASE("HashTable handles collisions, updates and rehashing") {
    HashTable table(1);
    REQUIRE(table.empty());
    REQUIRE(table.bucketCount() == 1);
    REQUIRE_FALSE(table.get("a").has_value());
    REQUIRE_FALSE(table.remove("a"));

    table.insert("a", "one");
    table.insert("b", "two");
    table.insert("a", "updated");
    REQUIRE(table.size() == 2);
    REQUIRE(table.bucketCount() > 1);
    checkValue(table.get("a"), "updated");
    checkValue(table.get("b"), "two");
    REQUIRE(table.contains("a"));
    REQUIRE_FALSE(table.contains("missing"));

    const auto entries = table.entries();
    REQUIRE(entries.size() == 2);
    REQUIRE(entries[0].first == "a");
    REQUIRE(entries[1].first == "b");
    REQUIRE(table.remove("a"));
    REQUIRE_FALSE(table.remove("a"));
    REQUIRE(table.size() == 1);

    for (int i = 0; i < 100; ++i) {
        table.insert("key" + std::to_string(i), std::to_string(i));
    }
    REQUIRE(table.size() == 101);
    for (int i = 0; i < 100; ++i) {
        checkValue(table.get("key" + std::to_string(i)), std::to_string(i));
    }
    table.clear();
    REQUIRE(table.empty());
    REQUIRE(table.entries().empty());

    HashTable zeroBuckets(0);
    zeroBuckets.insert("x", "y");
    checkValue(zeroBuckets.get("x"), "y");
}

TEST_CASE("CompleteBinaryTree stores values by levels") {
    CompleteBinaryTree tree;
    REQUIRE(tree.empty());
    REQUIRE(tree.isComplete());
    REQUIRE_FALSE(tree.search("A"));
    REQUIRE(tree.levelOrder().empty());
    REQUIRE(tree.inOrder().empty());
    REQUIRE(tree.preOrder().empty());

    for (const char* value : {"A", "B", "C", "D", "E", "F", "G"}) {
        tree.insert(value);
    }
    REQUIRE(tree.size() == 7);
    REQUIRE(tree.levelOrder() == Strings({"A", "B", "C", "D", "E", "F", "G"}));
    REQUIRE(tree.inOrder() == Strings({"D", "B", "E", "A", "F", "C", "G"}));
    REQUIRE(tree.preOrder() == Strings({"A", "B", "D", "E", "C", "F", "G"}));
    REQUIRE(tree.search("E"));
    REQUIRE_FALSE(tree.search("Z"));
    REQUIRE(tree.isComplete());

    CompleteBinaryTree copy(tree);
    REQUIRE(copy.levelOrder() == tree.levelOrder());
    CompleteBinaryTree assigned;
    assigned = tree;
    REQUIRE(assigned.preOrder() == tree.preOrder());
    CompleteBinaryTree moved(std::move(copy));
    REQUIRE(moved.levelOrder() == tree.levelOrder());
    CompleteBinaryTree moveAssigned;
    moveAssigned = std::move(moved);
    REQUIRE(moveAssigned.size() == 7);
    tree.clear();
    REQUIRE(tree.empty());
}

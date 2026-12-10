#include "tasks.h"
#include "BinarySearchTree.h"

#include <iostream>

int runTask5(std::istream& in, std::ostream& out) {
    BinarySearchTree tree;
    int value = 0;
    bool terminated = false;

    while (in >> value) {
        if (value == 0) {
            terminated = true;
            break;
        }
        tree.insert(value);
    }

    if (!terminated) {
        out << "Ошибка: последовательность должна заканчиваться нулём\n";
        return 1;
    }

    const std::vector<int> result = tree.leaves();
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (i) out << ' ';
        out << result[i];
    }
    out << '\n';
    return 0;
}

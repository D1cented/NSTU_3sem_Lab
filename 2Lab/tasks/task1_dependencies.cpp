#include "tasks.h"
#include "Stack.h"

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int runTask1(std::istream& in, std::ostream& out) {
    std::size_t taskCount = 0, dependencyCount = 0;
    if (!(in >> taskCount >> dependencyCount)) {
        out << "Ошибка: ожидались N и M\n";
        return 1;
    }

    std::vector<std::string> names(taskCount);
    std::unordered_map<std::string, int> index;
    for (std::size_t i = 0; i < taskCount; ++i) {
        if (!(in >> names[i]) || index.count(names[i])) {
            out << "Ошибка: неверное или повторяющееся имя задачи\n";
            return 1;
        }
        index[names[i]] = static_cast<int>(i);
    }

    // Ребро B -> A означает: B нужно выполнить до A.
    std::vector<std::vector<int>> next(taskCount);
    std::vector<int> indegree(taskCount, 0);
    for (std::size_t i = 0; i < dependencyCount; ++i) {
        std::string task, prerequisite;
        if (!(in >> task >> prerequisite) || !index.count(task) || !index.count(prerequisite)) {
            out << "Ошибка: неизвестная задача в зависимости\n";
            return 1;
        }
        next[index[prerequisite]].push_back(index[task]);
        ++indegree[index[task]];
    }

    // В стеке находятся задачи, для которых все зависимости уже выполнены.
    MyStack ready;
    for (std::size_t i = 0; i < taskCount; ++i) {
        if (indegree[i] == 0) ready.push(std::to_string(i));
    }

    std::size_t completed = 0;
    while (!ready.empty()) {
        int current = std::stoi(ready.peek());
        ready.pop();
        ++completed;
        for (int dependent : next[current]) {
            if (--indegree[dependent] == 0) ready.push(std::to_string(dependent));
        }
    }

    out << (completed == taskCount ? "Возможно" : "Невозможно") << '\n';
    return 0;
}
